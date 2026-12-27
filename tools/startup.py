"""Build resumable CRT startup blocks. No generated game data leaves the temp directory."""
import re
import os
import shutil
from collections import deque
from mount import mount
from milestones import verify
from dll import server
from boot import (ROOT, load, cs, json, pefile, Path, SimpleNamespace, translate_block,
                  subprocess, tempfile)


GAME = os.environ.get("GAME", "yuri")
if GAME not in ("ra2", "yuri"):
    raise ValueError(GAME)
VTABLE_START, VTABLE_END = (0x79a000, 0x7c9000) if GAME == "ra2" else (0x7e1604, 0x810000)
# Two 16-slot voxel renderer tables at 0x846840 (indexed call at 0x756843).
# Translucent construction previews use entries absent from startup traces.
YURI_RENDERERS = (
    0x756dd0, 0x756f80, 0x757120, 0x757360, 0x7575a0, 0x757790,
    0x757980, 0x757bf0, 0x757e70, 0x758030, 0x7581f0, 0x758430,
    0x7df7c0, 0x7df8c0, 0x7df9c0, 0x7dfae0, 0x7dfc00, 0x7dfd00,
)
# Array destructors pushed before the call to 0x40afd0 (CALL EBP at 0x40aff5).
YURI_DESTRUCTORS = (0x40d260, 0x50ff40, 0x6f25d0)
# Mission briefing (dialog 268) passes its callback in EDX at 63b196 / 65f62e.
# Save list sorting passes a comparator to qsort at 0x53c345 in RA2.
# The remaining dialog procedures for Delete Game, Game Controls and confirmation
# are passed via EDX, outside the direct call graph.
# Game Controls writes floating-point options through the CRT dispatch table.
# Campaign score dialog 259 loads EDX at 0x69a6ae / 0x6c8ed7.
SIDEBAR_CALLBACKS = {
    'ra2': (0x69a7d0, 0x63b270, 0x53c650, 0x53b650, 0x4cfc00, 0x5b48c0,
            0x787168, 0x786e12, 0x786e78, 0x786db8, 0x786e60),
    'yuri': (0x6c8ff0, 0x65f710, 0x559d30, 0x558cb0, 0x4e1fe0, 0x5d36a0,
             0x7ceed8, 0x7ceb82, 0x7cebe8, 0x7ceb28, 0x7cebd0, *YURI_RENDERERS, *YURI_DESTRUCTORS),
}
# Guest-side callbacks must also appear as code literals in translated blocks.
RA2_CALLBACKS = {
    0x4075b0, 0x4094d0, 0x41ba10, 0x45ecf0, 0x480c00, 0x49c3f0, 0x4a9af0, 0x4f0290, 0x4f8cf0, 0x511300, 0x511380,
    0x58b120, 0x5aae10, 0x5e7eb0, 0x5e8720, 0x5ecb00, 0x5ee460, 0x63b6a0, 0x682480, 0x69fc00, 0x6d98d0, 0x6ec270,
    0x6ec320, 0x717cd0, 0x771900,
}


def virtual_entries(image,code,bodies,span=256):
    tables = set()
    for body in bodies:
        for addr in re.findall(r'MOV dword ptr \[.*?\],0x([0-9a-f]+) ',body):
            # Direct callback slots (e.g. [esi+0x70] at 0x409ca7) and virtual tables.
            # Only consider these literals when a guest dispatch requests them.
            if span==256 and any(lo<=int(addr,16)<hi for lo,hi in code):
                yield int(addr,16)
            elif VTABLE_START <= int(addr,16) < VTABLE_END:
                tables.add(int(addr,16))
    for addr in sorted(tables):
        for slot in range(addr-image.base,addr-image.base+span,4):
            target = int.from_bytes(image.data[slot:slot+4],'little')
            if not any(a <= target < b for a,b in code):
                break
            yield target


def blocks(kit, image, entry, code, limit, existing=None, callbacks=None, edges=None, incremental=False, emit=translate_block):
    kit.RESUMABLE_STACKS = True
    engine = kit.Translator(image, set(), SimpleNamespace(eager_flags=True, x87_direct=True))
    image.md.detail = True
    todo = deque([entry])
    # YR CRT floating point hook and _initterm tables from 0x7cbdaf.
    tables = [(0x87beb8,0x87bebc),(0x815da8,0x815dbc),(0x812000,0x815da4)]
    # Verified virtual dispatch tables reached by startup constructors.
    tables += [(0x7ca304,0x7ca324),(0x7ca27c,0x7ca288),(0x7ca370,0x7ca380)]  # CRT backward copy
    tables += [(0x7f794c,0x7f7984),(0x7e1668,0x7e16a8),(0x7e37cc,0x7e37e8),
               (0x7e4d90,0x7e4db4),(0x7ed30c,0x7ed328),(0x7eb754,0x7eb774)]
    if entry == 0x4077df:
        todo.append(0x4015d0)  # callback assigned at 0x40107d
        tables = [(0x410260,0x4102b8),(0x413488,0x41348c),(0x413018,0x41302c),(0x413000,0x413014)]
    if entry == 0x40787f:
        todo.append(0x4015d0)
        tables=[(0x411218,0x41125c),(0x411260,0x4112bc),(0x4143e8,0x4143ec),(0x414018,0x41402c),(0x414000,0x414014)]
    if entry == 0x785aa0:
        tables=[(0x82ebf8,0x82ebfc),(0x7cc870,0x7cc884),(0x7c9000,0x7cc86c)]
    if callbacks:
        tables = []
        if incremental:
            todo.clear()
        todo.extend(callbacks)
    for a,b in tables:
        for slot in range(a,b,4):
            off = slot-image.base
            target = int.from_bytes(image.data[off:off+4],'little')
            if target:
                todo.append(target)
    result = {} if existing is None else existing
    if existing is not None and not callbacks:
        # Constructors store literal vtable addresses. Stop at the next non-code word.
        todo.clear()
        if GAME=="yuri": todo.extend([0x52b720,0x52b6a0,0x41c610,0x48bc20,0x7c8d20])  # qsort comparators
        todo.extend(virtual_entries(image,code,existing.values(),64))
    visited = set()
    while todo and len(result) < limit:
        pc = todo.popleft()
        if pc in visited or (pc in result and (not callbacks or incremental)) or not any(a <= pc < b for a,b in code):
            continue
        visited.add(pc)
        start = pc-image.base
        run = []
        pushed = []
        dialog_proc = None
        for ins in image.md.disasm(image.data[start:start+2048], pc):
            run.append((ins.address-image.base, ins.size))
            if (ins.id==cs.x86.X86_INS_MOV and ins.operands[0].type==cs.x86.X86_OP_REG
                    and ins.operands[0].reg==cs.x86.X86_REG_EDX and ins.operands[1].type==cs.x86.X86_OP_IMM):
                dialog_proc=ins.operands[1].imm
                if edges is not None and any(a<=dialog_proc<b for a,b in code):
                    edges.add(('callback',dialog_proc))
            if ins.id == cs.x86.X86_INS_PUSH and ins.operands[0].type == cs.x86.X86_OP_IMM:
                pushed.append(ins.operands[0].imm)
            if ins.group(cs.CS_GRP_RET):
                break
            if ins.group(cs.CS_GRP_CALL) or ins.group(cs.CS_GRP_JUMP):
                if ins.id != cs.x86.X86_INS_JMP:
                    todo.append(ins.address+ins.size)
                if ins.operands[0].type == cs.x86.X86_OP_IMM:
                    target = ins.operands[0].imm
                    todo.append(target)
                    if GAME=='yuri' and target in (0x622650,0x60d380) and dialog_proc and edges is not None:
                        edges.add(dialog_proc)
                    # The third argument to this constructor is called via [esi+4].
                    if GAME=='yuri' and target==0x628070 and len(pushed)>=3 and edges is not None:
                        edges.add(pushed[-3])
                    if GAME=='yuri' and target in (0x4068f0,0x40afd0,0x7c8b48):  # array constructors/destructors and qsort
                        todo.extendleft(pushed)
                break
        else:
            if not run: raise ValueError(hex(pc))
            todo.appendleft(ins.address+ins.size)
        if edges is not None:
            # Callbacks require a matching Win32 dispatch or a known guest call site.
            for addr in pushed:
                if any(a<=addr<b for a,b in code):
                    edges.add(('callback',addr))
            if ins.group(cs.CS_GRP_CALL) or ins.group(cs.CS_GRP_JUMP):
                if ins.id != cs.x86.X86_INS_JMP:
                    edges.add(ins.address+ins.size)
                if ins.operands[0].type == cs.x86.X86_OP_IMM:
                    edges.add(ins.operands[0].imm)
        if pc not in result:
            result[pc] = '\n'.join(emit(kit, engine, run))
        todo.extendleft(int(t,16) for t in re.findall(r"TAIL_FN[(]([0-9a-f]+)[)]", result[pc]))
    return result


def compile_module(tmp, launcher):
    tmp.mkdir(exist_ok=True)
    kit, tr, profile, blob, image = load(GAME, launcher)
    entry = int(profile['entry_va'],16)
    with pefile.PE(data=blob) as pe:
        code = [(image.base+s.VirtualAddress, image.base+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
        imports = {i.address:d.dll.decode().lower()+'!'+(i.name.decode() if i.name else f'#{i.ordinal}')
                   for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
        (tmp/'pe.bin').write_bytes(pe.get_memory_mapped_image())
    meta = dict(game=GAME,executable=profile['executable'],sha256=profile["sha256"],launcher=launcher,entry=entry,base=image.base,imports=imports)
    edges = set()
    units = blocks(tr, image, entry, code, 24000, edges=edges)
    if not launcher:
        blocks(tr, image, entry, code, 33000, units, edges=edges)
        if GAME=='yuri': blocks(tr,image,entry,code,46000,units,callbacks=[0x7b8610,0x7b8524,0x633179,0x633278,0x43823b,0x438250,0x52adac,0x52aba7,0x7ba3e7,0x65c3c4,0x65c381,0x6bd6b1,0x6c6380,0x6bc42a,0x6c642b],edges=edges)
        blocks(tr, image, entry, code, len(units)+4096, units, callbacks=list(SIDEBAR_CALLBACKS[GAME]),
               edges=edges, incremental=True)
        module,regions,info,callbacks = server(tmp,tr,GAME)
        meta['server'] = info
        units.update(blocks(tr,module,info['entry'],regions,12000,callbacks=callbacks+list(info['exports'].values())))
    (tmp/'meta.json').write_text(json.dumps(meta))
    cases = [f'{{{pc}, fn_{pc:08x}}},' for pc in sorted(units)]
    source = (ROOT/'web/startup.cpp.in').read_text()
    (tmp/'run.cpp').write_text(source.replace('@BLOCKS@','\n'.join(units.values()))
                               .replace('@CASES@','\n'.join(cases)))
    compiler = ['em++','-O0','-std=c++20','-I',kit/'runtime']
    subprocess.run([*compiler,'-c',tmp/'run.cpp','-o',tmp/'base.o'],check=True)
    if not launcher:
        edges.update(virtual_entries(image,code,units.values()))
        if GAME=='yuri': edges.update((0x402f60,0x407680,0x4093c0,0x4095b0,0x7775c0))  # WNDCLASS.lpfnWndProc assigned at 0x777c79
    if os.environ.get('AOT_CAPTURE') == '1':
        (tmp/'cached').write_text(json.dumps([units, []]))
    extend(tmp,launcher,compiler,tr,image,entry,code,units,edges)


def extend(tmp,launcher,compiler,tr,image,entry,code,units,edges):
    audio=[]
    if GAME=='yuri':
        audio = [int.from_bytes(image.data[a:a+4],'little')
                 for lo,hi in [(0x41632c,0x416358),(0x41636c,0x41637c)]
                 for a in range(lo,hi,4)] if not launcher else []
        edges.update(audio)
        edges.update((0x60f320,0x60f9a0,0x60f760))  # EnumChildWindows calls at 0x622f23..0x622f42
        # Subclass procedures selected by control class at 0x60fbd4..0x60ff05.
        edges.update((0x61c690,0x618d40,0x617250,0x61d950,0x61d6d0,0x614b30,0x614190,
                      0x6153e0,0x6137d0,0x61e700,0x612b70,0x6163a0,0x616980,0x61eca0,
                      0x612a60,0x610ca0,0x610570))
        edges.add(0x5c9b10)  # skirmish score dialog 264 at 0x5c9777, called at 0x62267f
        edges.add(0x5e66f0)  # map selection callback at 0x5e6904, called at 0x775a52
        edges.add(0x775b40)  # CreateDialogParamA at 0x775ca6
        edges.add(0x626660)  # passed at 0x62646c, invoked at 0x6264a1
        edges.add(0x725040)  # comparator pushed at 0x7247e3
        edges.add(0x407a60)  # callback assigned at 0x40796c
        edges.update((0x7cebe8,0x7ceb82,0x7ceb28,0x7cebd0,0x7ceed8))  # CRT callbacks at 0x7c8f5e
    elif not launcher:
        edges.add(0x5aae40)  # skirmish score dialog 264 at 0x5aaa9e, called at 0x5ff63f
        edges.add(0x5c67c0)  # map selection callback at 0x5c69bf, called at 0x735a52
        # Named handlers in the RA2 data table reached from 0x69bb9f.
        edges.update(int.from_bytes(image.data[p:p+4],"little")
                     for p in range(0x7f62f4-image.base,0x7f6318-image.base,8))
        # RA2 control subclass procedures selected in the dialog enumerator.
        edges.update((0x5f9fb0,0x5f6690,0x5f4ba0,0x5fb270,0x5faff0,0x5f22a0,0x5f1900,
                      0x5f2b50,0x5f0f40,0x5fc020,0x5f0320,0x5f3cf0,0x5f42d0,0x5fc330,0x5f0210))
        # RA2 audio dispatch and CRT copy switch tables (jump at 0x783450).
        for lo,hi in [(0x7ccdf4,0x7cce20),(0x7cce34,0x7cce44),
                      (0x78347c,0x783488),(0x783504,0x783524),(0x783570,0x783580)]:
            edges.update(int.from_bytes(image.data[p:p+4],'little')
                         for p in range(lo-image.base,hi-image.base,4))
    objects = [tmp/'base.o']
    subprocess.run([*compiler,'-I',ROOT.parent/'RecompCore/runtime','-c',ROOT/'web/ddraw.cpp',
                    '-o',tmp/'ddraw.o'],check=True)
    objects.append(tmp/'ddraw.o')
    # Each separately linked extension reserves one Wasm page.
    skirmish = not launcher and os.environ.get('SKIRMISH') == '1'
    arena_mb = 64 if skirmish else 24 if GAME=="ra2" else 12
    if skirmish and GAME=='ra2':
        # Indexed renderer call at 0x719bf3, two groups of 16 procedures.
        edges.update(int.from_bytes(image.data[p:p+4],'little')
                     for p in range(0x7f9de0-image.base,0x7f9e60-image.base,4))
    if skirmish and GAME=='yuri':
        edges.add(0x505f80)  # passed at 0x444fcd and 0x4450a9, called at 0x50631f
        edges.add(0x65fb60)  # pushed at 0x660587, called at 0x7bac7b
        # The combat path reached the virtual table ending at 0x7e48d8.
        edges.update(int.from_bytes(image.data[p:p+4],'little')
                     for p in range(0x7e46e4-image.base,0x7e48d8-image.base,4))
        edges.update(YURI_RENDERERS)
    hooks = ['#include "x86.h"']
    # Non-resumable return paths are unreachable in every translation unit.
    for symbol in ('recomp_index_of','recomp_is_call_return','recomp_module_lookup',
                   'recomp_module_is_call_return'):
        hooks.append(f'int {symbol}(uint32_t) {{ __builtin_trap(); }}')
    hooks.extend(['extern "C" __attribute__((import_module("env"), import_name("guest_more"))) int guest_more(X86*,uint32_t,uint32_t,uint32_t);',
                  f'alignas(16) static uint8_t scratch[{arena_mb}<<20];'])
    hooks.append('bool extend_block(X86* c,uint32_t p) {')
    hooks.append('return guest_more(c,p,uint32_t(scratch),uint32_t(scratch+sizeof scratch)); }')
    (tmp/'hooks.cpp').write_text('\n'.join(hooks))
    subprocess.run([*compiler,'-g2',*objects,tmp/'hooks.cpp','--no-entry',
                    '-sSTANDALONE_WASM','-sINITIAL_HEAP=336MB','-sEXPORTED_FUNCTIONS=_initGuest,_guestCapacity,_run,_reply,_stack,_last,_attach,_retval,_enterGuest,_selectThread,_spawnThread,_ddCreate,_ddInvoke,_ddPixels,_ddFill,_ddCopy,_ddFlip',
                    '-o',tmp/'debug.wasm'],check=True)
    if launcher:
        return

    variants=[os.environ.get('PROBE_SAVE','')]
    if skirmish and variants==['1']:
        variants.append('reload')
    for variant in variants:
        run_guest(tmp,compiler,tr,image,entry,code,units.copy(),edges.copy(),audio,skirmish,variant)


def run_guest(tmp,compiler,tr,image,entry,code,units,edges,audio,skirmish,variant):
    with subprocess.Popen(['node',ROOT/'tests/startup.mjs',tmp],
                          env=dict(os.environ,C3_EXTEND='1',PROBE_SAVE=variant),stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE) as proc:
        try:
            top = 0
            for line in proc.stdout:
                if not line.startswith(b'C3BLOCK '):
                    print(line.decode().rstrip(),flush=True)
                    continue
                target,base,end,callback=map(int,line.split()[1:])
                top=max(top,base)
                # RA2 passes these code literals to guest-side constructors,
                # comparators and thread entry points as well as Win32 callbacks.
                internal = GAME=='ra2' and target in RA2_CALLBACKS
                eligible=target in edges or ((callback or internal) and ('callback',target) in edges)
                if not eligible and skirmish:
                    # Calls at 0x5f4fa8 and 0x6f6d27 use +0x1b4 and +0x488. Search
                    # longer runs only after the startup dispatch set misses.
                    edges.update(virtual_entries(image,code,units.values(),2048))
                    eligible=target in edges
                if top+65536>end:
                    raise RuntimeError(f'extension arena exhausted at {target:#x}')
                if not eligible or target in units:
                    proc.stdin.write(b'\0')
                else:
                    compile_part(tmp,compiler,tr,image,entry,code,units,edges,audio,target,top)
                    top+=65536
                    proc.stdin.write(b'\1')
                proc.stdin.flush()
            if proc.wait():
                raise RuntimeError('guest test failed')
            verify(GAME,os.environ.get('MEDIA','skip'),json.loads((tmp/'events.json').read_text()))
        finally:
            if proc.poll() is None:
                proc.terminate()


def compile_part(tmp,compiler,tr,image,entry,code,units,edges,audio,target,arena):
    # Only extend independently identified code addresses observed during execution.
    old = set(units)
    starts = [target]+(audio if target in audio else [])
    # Neighbouring virtual destructors are often called in a single pass.
    starts.extend(sorted(pc for pc in edges if isinstance(pc,int) and pc not in units and abs(pc-target)<2048))
    for base in ((0x7e2070,0x7e85d4) if GAME=='yuri' else ()):
        offset=base-image.base
        table=[int.from_bytes(image.data[i:i+4],'little') for i in range(offset,offset+144,4)]
        if target in table:
            starts.extend(pc for pc in table if pc in edges)
    blocks(tr,image,entry,code,len(units)+1024,units,callbacks=starts,edges=edges,incremental=True)
    if target not in units:
        raise ValueError(hex(target))
    fresh = sorted(units.keys()-old)
    if os.environ.get('AOT_CAPTURE') == '1':
        with tempfile.NamedTemporaryFile('w', dir=tmp, suffix='.meta', delete=False) as part_file:
            json.dump([{pc:units[pc] for pc in fresh}, []], part_file)
    edges.update(virtual_entries(image,code,(units[pc] for pc in fresh)))
    header=(ROOT/'web/startup.cpp.in').read_text().split('struct GuestContext')[0]
    for symbol in ('recomp_index_of','recomp_is_call_return','recomp_module_lookup',
                   'recomp_module_is_call_return'):
        header+=f'int {symbol}(uint32_t) {{ __builtin_trap(); }}\n'
    part = [header, '#define TAIL_FN(addr) recomp_jump(c,0x##addr)']
    part.extend(units[pc] for pc in fresh)
    part.append('extern "C" int step(X86* cpu,uint32_t pc,uint8_t* mem) {g_mem=mem;')
    part.append('for (int i=0; i<32; ++i, pc=cpu->eip) { switch(pc) {')
    part.extend(f'case {pc}: fn_{pc:08x}(cpu); break;' for pc in fresh)
    part.append('default: return i!=0; }} return 1; }')
    path=tmp/'extra.cpp'
    path.write_text('\n'.join(part))
    subprocess.run([*compiler,'-c',path,'-o',tmp/'extra.o'],check=True)
    ld=Path(shutil.which('em++')).resolve().parents[1]/'bin/wasm-ld'
    subprocess.run([ld,'--no-entry','--import-memory','--import-undefined','--export=step',
                    '--export=__heap_base','--global-base='+str(arena),'-z','stack-size=32768',
                    tmp/'extra.o',subprocess.check_output(['em++','--print-file-name=libc.a'],text=True).strip(),'-o',tmp/'extra.wasm'],check=True)
    (tmp/'extra.json').write_text(json.dumps(fresh))
    print('Extended',hex(target),len(fresh),flush=True)


def main(tmp):
    mount(tmp,GAME)
    compile_module(tmp/'launcher', True)
    compile_module(tmp, False)


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as tmp:
        main(Path(tmp))
