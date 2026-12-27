"""Generate a separate experimental C++ source tree for the local MO profile."""
import argparse
from pathlib import Path
import json
import re
import shutil
from tempfile import TemporaryDirectory
from aot_audit import YURI_DESTRUCTORS
from startup import YURI_RENDERERS, blocks, load, pefile, translate_block, SimpleNamespace

def link(main,ares,out):
    if out.exists():raise FileExistsError(out)
    meta=json.loads((ares/'meta.json').read_bytes())
    _,tr,profile,blob,image=load('yuri')
    parts=json.loads((main/'manifest.json').read_bytes())
    known={pc for pcs in parts.values() for pc in pcs}
    rows=sorted(meta['bindings'],key=lambda r:r[0])
    sites={}
    for i,(pc,_,_,_) in enumerate(rows):sites.setdefault(pc,i)
    with pefile.PE(data=blob,fast_load=True) as pe:
        code=[(image.base+s.VirtualAddress,image.base+s.VirtualAddress+s.Misc_VirtualSize)
              for s in pe.sections if s.Characteristics & 0x20000000]
    callbacks=set(sites).union(YURI_RENDERERS, YURI_DESTRUCTORS)
    # Ares may compute its resume PC from the site plus displaced length.
    # Only accept whole instructions. Some sites always redirect elsewhere.
    for pc,size,_,_ in rows:
        data=image.data[pc-image.base:pc-image.base+size]
        if size and sum(i.size for i in image.md.disasm(data,pc))==size:
            callbacks.add(pc+size)
    for path in (ares/'src').glob('blocks*.cpp'):
        # A sign/borrow mask selects a resume address or zero. In particular
        # the Foehn hook at 0x31290ef can resume directly at RET 0x62fe43.
        instructions=re.findall(rb'/\* [0-9a-f]{8} (.*?) \*/',path.read_bytes())
        previous=None
        for instruction in instructions:
            match=re.fullmatch(rb'(MOV|AND) EAX,0x([4-7][a-f0-9]{5})',instruction)
            if match and (match[1]==b'MOV' or previous in (b'SBB EAX,EAX',b'SAR EAX,0x1f')):
                target=int(match[2],16)
                if any(lo<=target<hi for lo,hi in code):
                    callbacks.add(target)
            previous=instruction
    units=blocks(tr,image,0,code,len(known)+35000,dict.fromkeys(known),sorted(callbacks),incremental=True,game='yuri')
    if not sites.keys()<=units.keys() or len(units)>=len(known)+35000:raise ValueError('incomplete site coverage')
    engine=tr.Translator(image,set(),SimpleNamespace(eager_flags=True,x87_direct=True))
    header=(main/next(iter(parts))).read_text().split('void fn_',1)[0]
    def split(pc,body):
        # End the preceding basic block at every extension boundary, even
        # when it was previously an interior instruction.
        for match in re.finditer(r'/\* ([0-9a-f]{8}) ',body):
            point=int(match[1],16)
            if point<=pc or point not in sites:continue
            run=[(i.address-image.base,i.size) for i in image.md.disasm(image.data[pc-image.base:point-image.base],pc)]
            if not run or sum(n for _,n in run)!=point-pc:raise ValueError(hex(point))
            body='\n'.join(translate_block(tr,engine,run))+'\n'
            break
        if pc in sites:
            body=body.replace(f'fn_{pc:08x}(',f'fn_{pc+0x5000000:08x}(',1)
            body+=f'\nvoid fn_{pc:08x}(X86 *c) {{ omegaEnter(c,{sites[pc]}); }}\n'
        return body
    with TemporaryDirectory(dir=out.parent) as tmp:
        folder=Path(tmp)/'linked'
        src=folder/'src'
        src.mkdir(parents=True)
        decl='\nvoid omegaEnter(X86*,unsigned);\n'
        for name,pcs in list(parts.items()):
            prefix,*bodies=re.split(r'(?=void fn_[0-9a-f]{8}\()', (main/name).read_text())
            if len(bodies)!=len(pcs):raise ValueError(name)
            (src/name).write_text(prefix+decl+''.join(split(pc,b) for pc,b in zip(pcs,bodies)))
            parts[name]=pcs+[pc+0x5000000 for pc in pcs if pc in sites]
        extra=sorted(units.keys()-known)
        (src/'extra.cpp').write_text(header+decl+'\n'.join(split(pc,units[pc]) for pc in extra))
        parts['extra.cpp']=extra+[pc+0x5000000 for pc in extra if pc in sites]
        abi=(Path(__file__).resolve().parents[1]/'web/omega-abi.h').read_text()
        (src/'extension.cpp').write_text(abi+'\nconst OmegaBinding omegaBindings[]={\n'+
            ''.join(f'{{{pc},{entry}}},\n' for pc,_,_,entry in rows)+'{0,0}};\n'+f'const unsigned omegaCount={len(rows)};\n')
        parts['extension.cpp']=[0x20520]
        for name,pcs in json.loads((ares/'src/manifest.json').read_bytes()).items():
            shutil.copyfile(ares/'src'/name,src/name)
            parts[name]=pcs
        (src/'manifest.json').write_text(json.dumps(parts))
        if (main/'coverage.json').exists():
            shutil.copyfile(main/'coverage.json',src/'coverage.json')
        for name in ['license_ares.txt','data.bin','meta.json']:shutil.copyfile(ares/name,folder/name)
        folder.rename(out)
    print(len(sites),'sites',len(extra),'additional YR blocks')

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ['main','ares','output']:parser.add_argument(name,type=Path)
    args=parser.parse_args()
    link(args.main,args.ares,args.output)
