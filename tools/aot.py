"""Build the diagnostic guest entirely offline from trusted local translation caches."""
import argparse
from hashlib import sha256
import json
import re
import struct
import shutil
import subprocess
from bisect import bisect_right
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
CORE = ROOT.parent / 'RecompCore'
EXPORTS = ('initGuest guestCapacity run reply stack last attach retval enterGuest selectThread spawnThread '
           'ddCreate ddInvoke ddPixels ddFill ddCopy ddFlip').split()


def identity(cache):
    return {name:sha256((cache/name).read_bytes()).hexdigest()
            for name in ('meta.json','pe.bin','server.bin')}


def save_trace(cache, output):
    # A trace is generated C++, never a user upload or an untrusted build input.
    with output.open('x') as destination:
        json.dump({'identity':identity(cache),'blocks':collect(cache)},destination)


def collect(cache, extra=()):
    # A diagnostic may produce a different set of indirect targets per run.
    # Merge only traces from the same mapped image and host ABI.
    blocks = {}
    visited = set()
    def add(units, part):
        for key, body in units.items():
            if blocks.setdefault(int(key), body) != body:
                raise ValueError(f'conflicting translation at {int(key):#x} in {part}')

    for folder in (cache, *extra):
        if folder.is_file():
            trace = json.loads(folder.read_bytes())
            if trace['identity'] != identity(cache):
                raise ValueError(f'incompatible translation in {folder}')
            add(trace['blocks'], folder)
            continue
        if folder != cache:
            for name in ('meta.json','pe.bin','server.bin'):
                if (cache/name).read_bytes() != (folder/name).read_bytes():
                    raise ValueError(f'incompatible trace {folder}: {name}')
        for part in [folder/'cached', *sorted(folder.glob('*.meta')), *sorted(folder.glob('*.parts'))]:
            resolved = part.resolve()
            if resolved in visited:
                continue
            visited.add(resolved)
            payload = json.loads(part.read_bytes())
            units = payload if part.suffix == '.parts' else payload[0]
            add(units,part)
    return blocks


def dispatch_hooks():
    # Replace only the launch and registration table entries. No per-block launch checks in the hot loop.
    return {0x683c47: 'skirmishSetup<fn_00683c47>',
             0x6833aa: 'skirmishFinish<fn_006833aa,0x683cb7>',
             0x6ae31c: 'skirmishSetup<fn_006ae31c>',
             0x6ad703: 'skirmishFinish<fn_006ad703,0x6ae38c>',
             0x5138db: 'battleMenu<fn_005138db,0x5138f9,R_EBP,0x513905>',
             0x513bcd: 'battleFaction<fn_00513bcd,0xa35d64,0xa40b1c,0x513cbb>',
             0x52dc8c: 'battleMenu<fn_0052dc8c,0x52dcaa,R_ESI,0x52dcb6>',
             0x52df48: 'battleFaction<fn_0052df48,0xa83cfc,0xa8eb64,0x52e036>'}


def dispatcher(pcs):
    template = (ROOT/'web/startup.cpp.in').read_text()
    cases = [f'{{{pc}, fn_{pc:08x}}},' for pc in pcs]
    declarations = [f'void fn_{pc:08x}(X86*);' for pc in pcs]
    hooks = dispatch_hooks()
    for i, pc in enumerate(pcs):
        if pc in hooks:
            cases[i] = f'{{{pc}, {hooks[pc]}}},'
    declarations.append((ROOT/'web/battle.h').read_text())
    main = template.replace('@BLOCKS@', '\n'.join(declarations)).replace('@CASES@', '\n'.join(cases))
    main += '\nbool extend_block(X86*,uint32_t) { return false; }\n'
    for name in ('recomp_index_of','recomp_is_call_return','recomp_module_lookup',
                 'recomp_module_is_call_return'):
        main += f'int {name}(uint32_t) {{ __builtin_trap(); }}\n'
    return main


def generate(cache, src, extra=()):
    src.mkdir(parents=True)
    blocks = collect(cache,extra)
    pcs = sorted(blocks)
    (src/'main.cpp').write_text(dispatcher(pcs))
    header = '#include "x86.h"\n#include "intrinsics.h"\n#define TAIL_FN(addr) recomp_jump(c,0x##addr)\n'
    header += ("#include <setjmp.h>\njmp_buf *recomp_seh_frame_enter(X86*);\n"
               "void recomp_seh_land(X86*);\nvoid recomp_seh_frame_leave(X86*);\n")
    parts = {}
    for start in range(0,len(pcs),4096):
        chunk = pcs[start:start+4096]
        name = f'blocks_{chunk[0]:08x}.cpp'
        (src/name).write_text(header + '\n'.join(blocks[pc] for pc in chunk))
        parts[name] = chunk
    (src/'manifest.json').write_text(json.dumps(parts))
    print(cache, len(pcs), 'unique blocks', flush=True)


def move_feedback(src, parts, game, tmp):
    # Direct matches use a skirmish session. Only the local MoveFlash
    # constructor and cleanup must see multiplayer semantics: the marker
    # goes to the local animation list without spending a scenario ID.
    mode, sites = {
        'ra2': (0xa3d298, (0x4c6b8f, 0x4c6c06)),
        'yuri': (0xa8b238, (0x4d7f2e, 0x4d7fa6)),
    }[game]
    owner, = [name for name, pcs in parts.items() if sites[1] in pcs]
    text = (src/owner).read_text()
    for pc in sites:
        read = f'rd32(0x{mode:x}u);  /* {pc:08x} MOV EAX,'
        if text.count(read) != 2:
            raise ValueError(f'unexpected MoveFlash translation at {pc:x}')
        text = text.replace(read, 'peerFeedback ? 1u : '+read)
    patched = Path(tmp)/owner
    patched.write_text('extern bool peerFeedback;\n'+text)
    return patched


def compile_guest(src, dest, jobs, optimize, render_probe=False, fast_ra2=False, peer=False, static_arena=False, fast_yuri=False, fast_army=False, core=CORE, profile_edges=False, path_queries=False, scans=False, simd_display=False, audio=False, profile_names=False, limit_inlining=False, pixels=False, bulk=False, lookahead=False):
    if fast_army:
        fast_ra2 = static_arena = True
    flags = ['em++',f'-O{optimize}','-fno-strict-aliasing','-std=c++20','-I',core/'vendor/recomp-kit/runtime','-I',core/'runtime']
    omega = (src/'extension.cpp').is_file()
    if omega and not any((path/'license_ares.txt').is_file() for path in (src, dest)):
        raise ValueError('missing Ares license')
    if omega:
        flags.append('-DRECOMP_OMEGA=1')
        if fast_yuri:
            flags.extend(['-mtail-call', '-DRECOMP_OMEGA_CHAINS=1'])
    if fast_yuri and (fast_ra2 or not static_arena):
        raise ValueError("Yuri hot dispatch requires its own static arena build")
    if static_arena:
        if json.loads((dest/'meta.json').read_bytes())['launcher']:
            raise ValueError('static arena requires a main module')
        flags.append('-DRECOMP_STATIC_GUEST_ARENA=1')
    if bulk:
        flags.extend(["-DRECOMP_BULK_STRINGS", "-mbulk-memory"])
    exports = EXPORTS
    if render_probe:
        flags.append('-DRECOMP_RENDER_PROBE')
        exports = EXPORTS + ['redraw']
    if omega and fast_yuri and bulk:
        exports = exports + ['runBatch','batchCount']
    parts = json.loads((src/'manifest.json').read_bytes())
    with TemporaryDirectory(dir=dest) as tmp, ThreadPoolExecutor(jobs) as pool:
        def compile_one(path):
            obj = Path(tmp)/(path.stem+'.o')
            features=['-msimd128'] if path.name=='expand565.cpp' else []
            subprocess.run([*flags,*features,'-c',path,'-o',obj],check=True)
            return obj
        main = src/'main.cpp'
        if render_probe or fast_ra2 or not json.loads((dest/'meta.json').read_bytes())['launcher']:
            exports = exports + ['setBattle']
            # Reuse existing translation units without modifying the original
            # source package. Only the diagnostic dispatcher needs refreshing.
            pcs = sorted(pc for chunk in parts.values() for pc in chunk)
            if not pcs or len(set(pcs)) != len(pcs):
                raise ValueError('missing or duplicate translated blocks')
            main = Path(tmp)/'main.cpp'
            main.write_text(dispatcher(pcs))
        if fast_ra2 or static_arena:
            from hot_blocks import HOT, YURI_HOT, army_blocks, omega_blocks, specialize
            meta = json.loads((dest/'meta.json').read_bytes())
            if (fast_ra2 and meta['game']!='ra2') or meta['launcher']:
                raise ValueError('expected the RA2 main program')
            if fast_yuri and not omega and meta['game']!='yuri':
                raise ValueError('expected the Yuri main program')
            hot=HOT if fast_ra2 else YURI_HOT if fast_yuri else set()
            chains = None
            if omega and fast_yuri:
                hot = omega_blocks(parts)
                # Only chain addresses whose dispatcher entry is the unmodified
                # translated function. Keep menu/registration hooks on dispatch.
                chains = set(pcs) - hot - dispatch_hooks().keys()
            if fast_army:
                hot = hot | army_blocks(parts)
            specialize(src,parts,main.read_text(),core/'vendor/recomp-kit/runtime',Path(tmp),hot,chains=chains,path_queries=path_queries,scans=scans,audio=audio,pixels=pixels,lookahead=lookahead)
            src = Path(tmp)
        if profile_edges:
            if not fast_army:
                raise ValueError('edge profiling requires --fast-army')
            exports = exports + ['nextPC']
            with main.open('a') as output:
                output.write('\nextern "C" uint32_t nextPC() { return cpu.eip; }\n')
        paths = [main, ROOT/'web/ddraw.cpp', *(src/name for name in parts)]
        if peer:
            meta = json.loads((dest/'meta.json').read_bytes())
            if meta['launcher']:
                raise ValueError('expected a main translation')
            # Patch the temporary translation after hot-block specialization.
            # Never allow the dispatcher to retain a second, unpatched copy.
            if fast_ra2 or static_arena:
                sites = ('004c6b8f','004c6c06') if meta['game']=='ra2' else ('004d7f2e','004d7fa6')
                dispatcher_text = main.read_text()
                if any(f'/* {site} MOV EAX,' in dispatcher_text for site in sites):
                    raise ValueError('MoveFlash inlined before peer specialization')
            patched = move_feedback(src, parts, meta['game'], tmp)
            paths[paths.index(src/patched.name)] = patched
            with main.open('a') as output:
                output.write('\nbool peerFeedback = false;\nextern "C" void enablePeerFeedback() { peerFeedback = true; }\n')
            exports = exports + ['enablePeerFeedback']
        if simd_display:
            paths.append(ROOT/'web/expand565.cpp')
            exports = exports + ['rgbaBuffer','convertPairs']
        objects = list(pool.map(compile_one, paths))
        if profile_names:
            flags.append('--profiling-funcs')
        if limit_inlining:
            # Binaryen otherwise folds even large single-caller helpers back
            # into run after clang has respected the C++ noinline attribute.
            flags.append('-sBINARYEN_EXTRA_PASSES=--one-caller-inline-max-function-size=128')
        subprocess.run([*flags,*objects,'--no-entry','-sSTANDALONE_WASM',
                        '-sINITIAL_HEAP=16MB' if static_arena else '-sINITIAL_HEAP=656MB' if omega else '-sINITIAL_HEAP=336MB','-sEXPORTED_FUNCTIONS='+','.join('_'+s for s in exports),
                        '-o',Path(tmp)/'debug.wasm'],check=True)
        (Path(tmp)/'debug.wasm').replace(dest/'debug.wasm')


def guest_data(path, src, base):
    image = path.read_bytes()
    data = bytearray(len(image))
    pe = struct.unpack_from('<I',image,60)[0]
    # Keep the directory RVA used by web/dialog.mjs, without PE headers.
    data[136:140] = image[pe+136:pe+140]
    table = pe+24+struct.unpack_from('<H',image,pe+20)[0]
    parts = json.loads((src/'manifest.json').read_bytes())
    pcs = sorted(p for chunk in parts.values() for p in chunk)
    targets = set(pcs)
    # Indexed jump tables and literal pools can share sections with instructions.
    # Preserve referenced data up to the next block boundary.
    refs = set()
    for name in parts:
        refs.update(int(v,16) for v in re.findall(rb'\[[^\]\n]*?0x([0-9a-f]{6,8})[^\]\n]*?\]',
                                                 (src/name).read_bytes()))
    for i in range(struct.unpack_from('<H', image,pe+6)[0]):
        section = table+40*i
        size,start,raw = struct.unpack_from('<III',image,section+8)
        end = min(len(image), start+max(size,raw))
        if not struct.unpack_from('<I',image,section+36)[0] & 0x20000000:
            data[start:end] = image[start:end]
            continue
        for addr in refs:
            offset = addr-base
            if start <= offset < end:
                j = bisect_right(pcs,addr)
                stop = min(end,offset+4096,pcs[j]-base if j<len(pcs) else end)
                # Backward CRT copy indexes a switch table from its final slot.
                while offset >= start+4 and struct.unpack_from('<I',image,offset-4)[0] in targets:
                    offset -= 4
                data[offset:stop] = image[offset:stop]
    return data


def assets(cache, out):
    mount = json.loads((cache/'mount.json').read_bytes())
    entries = {}
    with open(mount['image'],'rb') as disk, (out/'assets.bin').open('wb') as pack:
        disk.seek(454)
        disk.seek(int.from_bytes(disk.read(4),'little')*512)
        boot = disk.read(512)
        # The startup harness reads only the volume identity and cluster size.
        volume = bytearray(512)
        volume[13] = boot[13]
        volume[39:54] = boot[39:54]
        pack.write(bytes(512)+volume)
        pack.seek(454)
        pack.write((1).to_bytes(4,'little'))
        pack.seek(1024)
        for name,ranges in mount['entries'].items():
            if name.lower().endswith(('.exe','.dll')):
                continue
            start = pack.tell()
            for a,b in ranges:
                disk.seek(a)
                chunk = disk.read(b-a)
                if len(chunk)!=b-a:
                    raise ValueError(name)
                pack.write(chunk)
            entries[name] = [[start,pack.tell()]]
    manifest = dict(game=mount['game'],image='assets.bin',entries=entries)
    (out/'mount.json').write_text(json.dumps(manifest))


def package(cache,out):
    assets(cache,out)
    for sub in ('launcher',''):
        dest = out/sub
        shutil.copyfile(cache/sub/'meta.json',dest/'meta.json')
        meta = json.loads((dest/'meta.json').read_bytes())
        data = guest_data(cache/sub/'pe.bin',dest/'src',meta['base'])
        (dest/'pe.bin').write_bytes(data)
        if not sub:
            server = guest_data(cache/'server.bin',dest/'src',meta['server']['base'])
            (out/'server.bin').write_bytes(server)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output',type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--cache',type=Path,help='trusted cached translations from a single profile')
    mode.add_argument('--capture', choices=['ra2','yuri'], help='trace a fresh startup in a temporary directory')
    mode.add_argument('--rebuild',action='store_true',help='compile existing generated C++ only')
    parser.add_argument('--trace-only',action='store_true',
                        help='write a reusable private main-program translation trace instead of a package')
    parser.add_argument('--merge',type=Path,action='append',default=[],
                        help='additional matching trusted main-program trace or cache directory')
    parser.add_argument('--fast-ra2',action='store_true',help='inline frequently executed RA2 guest blocks')
    parser.add_argument('--profile-edges', action='store_true', help='export nextPC for army slice sampling')
    parser.add_argument('--fast-army',action='store_true',help='RA2 static arena with SOV01T crowd and draw loops')
    parser.add_argument('--fast-yuri',action='store_true',help='inline Yuri pixel loops with a static guest arena')
    parser.add_argument('--static-arena',action='store_true',help='experiment with a fixed main guest arena and direct code lookup')
    parser.add_argument('--render-probe',action='store_true',help='experimental main-thread redraw entry for local measurements')
    parser.add_argument('-j',type=int,default=4)
    parser.add_argument('-O',type=int,choices=range(4),default=0)
    args = parser.parse_args()
    if args.profile_edges and not args.fast_army:
        parser.error('--profile-edges requires --fast-army')
    out = args.output.resolve()
    if args.trace_only and (args.rebuild or args.merge):
        parser.error('--trace-only needs a single --capture or --cache source')
    if args.merge and args.rebuild:
        parser.error('--merge requires --cache or --capture')
    if args.capture:
        import os
        if out.exists():
            parser.error('output directory already exists')
        os.environ.update(GAME=args.capture, AOT_CAPTURE='1')
        import startup
        with TemporaryDirectory() as scratch:
            startup.main(Path(scratch))
            if args.trace_only:
                return save_trace(Path(scratch),out)
            prepare(Path(scratch),out,args.merge)
    elif args.cache:
        if args.trace_only:
            return save_trace(args.cache,out)
        prepare(args.cache,out,args.merge)
    for sub in ('launcher',''):
        compile_guest(out/sub/'src',out/sub,args.j,args.O,args.render_probe and not sub,args.fast_ra2 and not sub,
                      static_arena=(args.static_arena or args.fast_yuri) and not sub,fast_yuri=args.fast_yuri and not sub,
                      fast_army=args.fast_army and not sub, simd_display=not sub and (args.fast_army or args.fast_yuri),
                      profile_edges=args.profile_edges and not sub)


def prepare(cache,out,extra=()):
    out.mkdir(parents=True)
    for sub in ('launcher',''):
        generate(cache/sub,out/sub/'src',() if sub else extra)
    package(cache,out)


if __name__ == '__main__':
    main()
