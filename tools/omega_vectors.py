"""Offline C++ lowering for vector forms in the pinned 3.3.6 CRT only."""
from copy import copy
import re


def register(op):
    if not re.fullmatch('XMM[0-7]', op):
        raise ValueError(op)
    return f'c->xmm[{op[-1]}]'


def general(op):
    return 'c->r[%d]' % ('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI').index(op)


def string_index(a, address, mode):
    # Unsigned byte, implicit lengths, positive polarity. 0x0c is ordered
    # substring (including partial matches at the right edge), 0x40 finds
    # the last match of any byte. A zero terminator is never a valid byte.
    if mode not in (12,64):
        raise ValueError(mode)
    match = ('bool hit=true; for(unsigned j=0;j<n && i+j<16;++j) '
             'if(i+j>=m || a[j]!=b[i+j]) { hit=false; break; }' if mode==12 else
             'bool hit=false; for(unsigned j=0;j<n && i<m;++j) hit |= a[j]==b[i];')
    return [f'const auto *a=(const uint8_t*){a}; uint8_t b[16];',
            f'for(unsigned i=0;i<16;++i) b[i]=rd8({address}-16u+i);',
            'unsigned n=0,m=0,mask=0;',
            'while(n<16 && a[n]) ++n;',
            'while(m<16 && b[m]) ++m;',
            'for(unsigned i=0;i<16;++i) { '+match+' if(hit) mask|=1u<<i; }',
            'c->r[1]=mask ? '+('__builtin_ctz(mask)' if mode==12 else '31-__builtin_clz(mask)')+' : 16;',
            'c->eflags_cf=mask!=0; c->eflags_of=mask&1; c->eflags_sf=n<16;',
            'c->eflags_zf=m<16; c->eflags_af=c->eflags_pf=0;']


def lower(m, ops):
    if m=='XGETBV':
        # XCR0=1 for the scalar CPU advertised by recomp_cpuid. ECX was
        # cleared immediately before this instruction in the CRT probe.
        return ['c->r[0]=1; c->r[2]=0;']
    if m=='VPXOR' and ops==['XMM1','XMM1','XMM1']:
        return ['memset(c->xmm[1],0,16);']
    if m=='VPERMQ':
        idx={'ymm1, ymmword ptr [esi], 0x1b':1,'ymm0, ymmword ptr [edi], 0x1b':0}[ops[0]]
        return [f'for(unsigned j=0;j<4;++j) wide[{idx}][j]=rd64(c->r[{7-idx}]+24-8*j);',
                f'memcpy(c->xmm[{idx}],wide[{idx}],16);']
    if m=='VMOVDQU':
        idx={'ymmword ptr [esi], ymm0':0,'ymmword ptr [edi], ymm1':1}[ops[0]]
        return [f'for(unsigned j=0;j<4;++j) wr64(c->r[{6+idx}]+8*j,wide[{idx}][j]);']
    if m in ('VPCMPEQB','VPCMPEQW'):
        # Both scans compare with YMM1 zeroed by VPXOR. The 256-bit result
        # is consumed by VPMOVMSKB in this same block, before VZEROUPPER.
        addr,width={('VPCMPEQB','ymm0, ymm1, ymmword ptr [ecx]'):(1,1),
                    ('VPCMPEQW','ymm0, ymm1, ymmword ptr [edi]'):(7,2)}[m,ops[0]]
        return [f'for(unsigned j=0;j<32;j+={width}) memset((uint8_t*)wide[0]+j,rd{width*8}(c->r[{addr}]+j)?0:255,{width});',
                'memcpy(c->xmm[0],wide[0],16);']
    if m=='VPMOVMSKB' and ops==['eax, ymm0']:
        return mask('c->r[0]','wide[0]',32)
    if m=='PMOVMSKB':
        return mask(general(ops[0]),register(ops[1]),16)
    if m=='PEXTRW' and ops[2]=='0x0':
        return [f'{general(ops[0])}={register(ops[1])}[0]&65535u;']
    if m not in {'ADDPD','SUBPD','MULPD','PSUBD','PSHUFLW','PALIGNR','PINSRB',
                 'PSRLDQ','PSLLQ','PSRLQ','PCMPEQB','PCMPEQW','PCMPISTRI'}:
        return None
    d=register(ops[0])
    if m=='PCMPISTRI':
        addr={'xmmword ptr [%s + -0x10]'%r:general(r) for r in ('EAX','EDI','ESI')}
        return string_index(d,addr[ops[1]],int(ops[2],16))
    if m=='PSRLDQ' and ops[1]=='0x1':
        return [f'memmove({d},(uint8_t*){d}+1,15); ((uint8_t*){d})[15]=0;']
    if m=='PINSRB' and ops[2]=='0xf':
        return [f'((uint8_t*){d})[15]=(uint8_t){general(ops[1])};']
    if m in ('PSLLQ','PSRLQ'):
        count=ops[1] if ops[1].startswith('0x') else '0'
        op='<<' if m=='PSLLQ' else '>>'
        return [f'uint64_t v[2],n={count}; memcpy(v,{d},16);',
                *([] if count!='0' else [f'memcpy(&n,{register(ops[1])},8);']),
                f'for(auto &x:v) x=n<64 ? x{op}n : 0;',f'memcpy({d},v,16);']
    if m in ('PCMPEQB','PCMPEQW'):
        width=1 if m=='PCMPEQB' else 2
        load=([f'memcpy(b,{register(ops[1])},16);'] if ops[1].startswith('XMM') else
              ['for(unsigned j=0;j<16;++j) b[j]=rd8(c->r[0]+j+%d);' %
               {'xmmword ptr [EAX]':0,'xmmword ptr [EAX + 0x10]':16}[ops[1]]])
        return [f'auto *a=(uint8_t*){d}; uint8_t b[16];',*load,
                f'for(unsigned j=0;j<16;j+={width}) memset(a+j,memcmp(a+j,b+j,{width})?0:255,{width});']
    s=register(ops[1])
    if m=='PALIGNR' and ops[2] in ('0x4','0x8','0xc'):
        return [f'uint8_t v[32]; memcpy(v,{s},16); memcpy(v+16,{d},16);',
                f'memcpy({d},v+{ops[2]},16);']
    if m=='PSHUFLW' and ops[2]=='0x0' and d==s:
        return [f'{d}[0]={d}[1]=({s}[0]&65535u)*65537u;']
    if m=='PSUBD':
        return [f'for(unsigned j=0;j<4;++j) {d}[j]-={s}[j];']
    op={'ADDPD':'+','SUBPD':'-','MULPD':'*'}[m]
    return [f'double a[2],b[2]; memcpy(a,{d},16); memcpy(b,{s},16);',
            f'for(unsigned j=0;j<2;++j) a[j]{op}=b[j];',f'memcpy({d},a,16);']


def mask(dest,src,width):
    return ['uint32_t mask=0;',
            f'for(unsigned j=0;j<{width};++j) mask|=uint32_t(((uint8_t*){src})[j]>>7)<<j;',
            f'{dest}=mask;']


def translate_crt(kit, engine, run):
    # Keep the pinned translator unchanged. The lowerings are scoped to
    # verified CRT blocks, never to ordinary game or extension code.
    from boot import translate_block
    class CrtTranslator(kit.Translator):
        def _emit(self, fn, i, ins, m, nxt, live):
            body=lower(m,ins.ops)
            return body if body is not None else super()._emit(fn,i,ins,m,nxt,live)
    image=copy(engine.image)
    def decode(ci):
        if 'ymm' in ci.op_str:
            return kit.Insn(ci.address,ci.mnemonic.upper(),None,[ci.op_str],
                            f'{ci.address:08x}  {ci.mnemonic.upper()} {ci.op_str}')
        return engine.image.to_insn(ci)
    image.to_insn=decode
    from types import SimpleNamespace
    tr=CrtTranslator(image,set(),SimpleNamespace(eager_flags=True,x87_direct=True))
    lines=list(translate_block(kit,tr,run))
    if any('wide[' in line for line in lines):
        lines.insert(1,'    uint64_t wide[2][4];')
    return lines
