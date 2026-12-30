"""Compile existing C++ translation units, with no capture or image reader."""
import json
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
CORE = ROOT/'core' if (ROOT/'core').is_dir() else ROOT.parent/'RecompCore'
EXPORTS = ('initGuest guestCapacity run reply stack last attach retval enterGuest selectThread spawnThread '
           'ddCreate ddInvoke ddPixels ddFill ddCopy ddFlip').split()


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


def compile_guest(src, dest, jobs, optimize, render_probe=False, fast_ra2=False, peer=False, static_arena=False, fast_yuri=False, fast_army=False, core=CORE, profile_edges=False, path_queries=False, scans=False, simd_display=False, audio=False, profile_names=False, limit_inlining=False, pixels=False, bulk=False, lookahead=False, static_source=None, exports=EXPORTS):
    if fast_army:
        fast_ra2 = static_arena = True
    flags = ['em++',f'-O{optimize}','-fno-strict-aliasing','-std=c++20','-I',core/'vendor/recomp-kit/runtime','-I',core/'runtime']
    omega = (src/'extension.cpp').is_file()
    if omega and not any((path/'license_ares.txt').is_file() for path in (src, dest)):
        raise ValueError('missing Ares license')
    if omega:
        flags.append('-DRECOMP_OMEGA=1')
    if fast_yuri or fast_army:
        flags.extend(['-mtail-call', '-DRECOMP_OMEGA_CHAINS=1'])
    if fast_yuri and (fast_ra2 or not static_arena):
        raise ValueError("Yuri hot dispatch requires its own static arena build")
    if static_arena:
        if json.loads((dest/'meta.json').read_bytes())['launcher']:
            raise ValueError('static arena requires a main module')
        flags.append('-DRECOMP_STATIC_GUEST_ARENA=1')
    if bulk:
        flags.extend(["-DRECOMP_BULK_STRINGS", "-mbulk-memory"])
    if render_probe:
        flags.append('-DRECOMP_RENDER_PROBE')
        exports = exports + ['redraw']
    if fast_army and bulk:
        flags.append('-DRECOMP_RA2_BATCH=1')
    if (fast_yuri or fast_army) and bulk:
        exports = exports + ['runBatch','batchCount']
    parts = json.loads((src/'manifest.json').read_bytes())
    with TemporaryDirectory(dir=dest) as tmp, ThreadPoolExecutor(jobs) as pool:
        def compile_one(path):
            obj = Path(tmp)/(path.stem+'.o')
            # The main dispatcher can search four guest references at once
            # on builds which already require SIMD for the RGB565 surface.
            simd_scan = path.name=='main.cpp' and simd_display and (fast_army or fast_yuri)
            features=['-msimd128'] if simd_scan or path.name=='expand565.cpp' else []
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
            from hot_blocks import HOT, army_blocks, omega_blocks, specialize
            meta = json.loads((dest/'meta.json').read_bytes())
            if (fast_ra2 and meta['game']!='ra2') or meta['launcher']:
                raise ValueError('expected the RA2 main program')
            if fast_yuri and not omega and meta['game']!='yuri':
                raise ValueError('expected the Yuri main program')
            hot = HOT if fast_ra2 else set()
            chains = None
            if fast_yuri:
                hot = omega_blocks(parts)
            if fast_army:
                hot = hot | army_blocks(parts)
            if fast_yuri or fast_army:
                # specialize also adds inline cases for audio, pixels and
                # movement. Exclude the final set there, before linking edges.
                chains = set(pcs) - dispatch_hooks().keys()
            specialize(src,parts,main.read_text(),core/'vendor/recomp-kit/runtime',Path(tmp),hot,
                       chains=chains,yuri=fast_yuri,path_queries=path_queries,scans=scans,
                       audio=audio,pixels=pixels,lookahead=lookahead)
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
        if static_source is not None:
            paths.append(static_source)
            exports = exports + ['initializeData', 'regionSize']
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
