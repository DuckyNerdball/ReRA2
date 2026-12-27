"""Build the diagnostic guest entirely offline from trusted local translation caches."""
import argparse
from hashlib import sha256
import json
import re
import struct
import shutil
from bisect import bisect_right
from pathlib import Path
from tempfile import TemporaryDirectory

from guest_compiler import ROOT, CORE, EXPORTS, dispatcher, dispatch_hooks
import guest_compiler


def compile_guest(*args, **kwargs):
    # Diagnostic probes can extend the export list for an individual run.
    return guest_compiler.compile_guest(*args, exports=EXPORTS, **kwargs)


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
