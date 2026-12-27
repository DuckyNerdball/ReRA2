"""One-time importer for trusted private program data. Never imported by the compiler."""
import argparse
import json
from hashlib import sha256
from pathlib import Path
import re
import shutil
from struct import calcsize, unpack_from
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]


def emit(path, name, image, meta, pcs):
    base = meta['base']
    raw = bytearray(image)
    if len(raw) < 140 or len(raw) % 4 or base < 4096 or base + len(raw) > 0x4000000:
        raise ValueError('invalid region')
    tables = {}

    def take(kind, table, pos, fmt, convert=str):
        fields = unpack_from('<' + fmt, raw, pos)
        size = calcsize('<' + fmt)
        raw[pos:pos+size] = bytes(size)
        tables.setdefault((kind, table), []).append((pos, ', '.join(map(convert, fields))))
        return fields

    # The host walks these directory records by relative offset.
    root, = unpack_from('<I', raw, 136)
    visited = set()

    def directory(pos, depth):
        if pos in visited or depth > 4 or pos % 4 or pos + 16 > len(raw):
            raise ValueError('invalid resource tree')
        visited.add(pos)
        fields = take('Directory', 'directories', pos, 'IIHHHH')
        if pos + 16 + 8 * sum(fields[-2:]) > len(raw):
            raise ValueError('directory outside region')
        for i in range(sum(fields[-2:])):
            _, child = take('Entry', 'entries', pos+16+i*8, 'II', hex)
            addr = root + (child & 0x7fffffff)
            if addr % 4 or addr + 16 > len(raw):
                raise ValueError('invalid resource entry')
            if child >> 31:
                directory(addr, depth+1)
            else:
                start, length, _, _ = take('Resource', 'resources', addr, 'IIII', hex)
                if start + length > len(image):
                    raise ValueError('resource outside region')

    if root:
        take('Word', 'resourceRoot', 136, 'I', hex)
        directory(root, 0)

    slots = set(map(int, meta['imports']))
    for offset in range(0, len(raw), 4):
        value, = unpack_from('<I', raw, offset)
        if not value:
            continue
        if base + offset in slots:
            take('Word', 'importSlots', offset, 'I', hex)
        elif value in pcs:
            take('Address', 'codePointers', offset, 'I', hex)
        elif base <= value < base + len(raw):
            take('Address', 'dataPointers', offset, 'I', lambda v: f'base + {v-base:#x}')

    for wide, pattern in [(True, rb'(?:[ -~]\x00){4,}(?=\x00\x00)'),
                          (False, rb'[ -~]{4,}(?=\x00)')]:
        for match in re.finditer(pattern, bytes(raw)):
            start, end = match.span()
            if wide and start % 2:
                continue
            text = match.group()[::2 if wide else 1].decode('ascii')
            key = ('Wide', 'wideStrings') if wide else ('Text', 'strings')
            tables.setdefault(key, []).append((start, ('u' if wide else '') + json.dumps(text)))
            raw[start:end] = bytes(end-start)

    # Preserve unclassified scalar bit patterns, including partial words on
    # both sides of an unaligned string. Restore strings after scalar fields.
    for offset in range(0, len(raw), 4):
        value, = unpack_from('<I', raw, offset)
        if value:
            take('Word', 'resourceWords' if root and offset >= root else 'scalars', offset, 'I', hex)
    with path.open('w') as out:
        print(f'namespace {name} {{\nusing namespace initial;', file=out)
        print(f'constexpr uint32_t base = {base:#x}, size = {len(image):#x};', file=out)
        for (kind, table), rows in tables.items():
            print(f'constexpr {kind} {table}[] = {{', file=out)
            for pos, fields in rows:
                print(f'    {{{pos:#x}, {fields}}},', file=out)
            print('};', file=out)
        print('void initialize() {\n    auto dst = g_mem + base;\n    std::memset(dst, 0, size);', file=out)
        for kind, table in sorted(tables, key=lambda row: row[0] in ('Text', 'Wide')):
            print(f'    install(dst, {table});', file=out)
        print('}\n}', file=out)
    return dict(base=base, size=len(image), sha256=sha256(image).hexdigest(),
                records={k: len(rows) for (_, k), rows in tables.items()})


def module(path, regions):
    with path.open('w') as out:
        print('#include "../web/static_data.hpp"', file=out)
        for name in regions:
            print(f'#include "{name}.inc"', file=out)
        for func in ('regionSize', 'initializeData'):
            print(f'extern "C" uint32_t {func}(uint32_t id) {{\n    switch (id) {{', file=out)
            for i, name in enumerate(regions):
                ns = name.replace('-', '_')
                init = f'{ns}::initialize(); ' if func == 'initializeData' else ''
                print(f'    case {i}: {init}return {ns}::size;', file=out)
            print('    default: return 0;\n    }\n}', file=out)


def migrate(kit, data):
    static = kit / 'static'
    static.mkdir()
    versions = json.loads((data/'versions.json').read_bytes())
    regions, modules = {}, {}
    targets = json.loads((kit/'targets.json').read_bytes())
    required = {'ra2','ra2-launcher','yuri','yuri-launcher'}
    if set(targets) not in (required, required | {'omega'}):
        raise ValueError('unexpected module list')
    for name in sorted(targets):
        game, _, launcher = name.partition('-')
        owner = 'yuri' if name == 'omega' else game
        cfg = json.loads((data/versions[owner]['config']).read_bytes())
        code = data/'omega' if game == 'omega' else (data/cfg['wasm']).parent
        checks = json.loads((code/'checksums.json').read_bytes())
        prefix = 'launcher/' if launcher else ''
        wasm = prefix + 'debug.wasm' if launcher or game == 'omega' else game+'.wasm'
        if checks[wasm] != targets[name]:
            raise ValueError(f'mismatched source and data versions for {name}')

        def read(filename):
            value = (code/filename).read_bytes()
            if sha256(value).hexdigest() != checks[filename]:
                raise ValueError(filename)
            return value

        meta = json.loads(read(prefix+'meta.json'))
        parts = json.loads((kit/'src'/game/(launcher or 'main')/'manifest.json').read_bytes())
        pcs = {pc for chunk in parts.values() for pc in chunk}
        image = read('data.bin' if name == 'omega' else prefix+'pe.bin')
        regions[name] = emit(static/(name+'.inc'), name.replace('-', '_'), image, meta, pcs)
        if not launcher and game != 'omega':
            shared = read('server.bin')
            if 'server' not in regions:
                regions['server'] = emit(static/'server.inc', 'server', shared, meta['server'], pcs)
            elif sha256(shared).hexdigest() != regions['server']['sha256'] or meta['server']['base'] != regions['server']['base']:
                raise ValueError('different shared component')
        names = ['yuri', 'server', 'omega'] if game == 'omega' else [name] if launcher else [name, 'server']
        modules[name] = dict(file=name+'.wasm', regions=names, meta=meta)
        module(static/(name+'.cpp'), names)
    (static/'layout.json').write_text(json.dumps(dict(regions=regions, modules=modules), indent=2))
    shutil.copyfile(ROOT/'web/static_data.hpp', kit/'web/static_data.hpp')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('source', 'data', 'output'):
        parser.add_argument(key, type=Path)
    args = parser.parse_args()
    if args.output.resolve().is_relative_to(args.source.resolve()):
        parser.error('select an output outside the input kit')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    if args.output.exists():
        raise FileExistsError(args.output)
    with TemporaryDirectory(dir=args.output.parent) as tmp:
        kit = Path(tmp)/'kit'
        for path in args.source.rglob('*'):
            if path.is_symlink() or path.suffix.lower() in ('.bin', '.exe', '.mix', '.wasm', '.dll', '.o'):
                raise ValueError(f'expected a source-only input: {path}')
        shutil.copytree(args.source, kit, ignore=shutil.ignore_patterns('__pycache__'))
        for item in ('tools/guest_compiler.py', 'tools/verify_static.mjs', 'tools/source_build.py', 'tools/source_site.py', 'tools/audit-stage.mjs', 'web/runtime.mjs'):
            shutil.copyfile(ROOT/item, kit/item)
        shutil.copyfile(ROOT/'docs/source-kit.md', kit/'README.md')
        (kit/'tools/aot.py').unlink(missing_ok=True)
        migrate(kit, args.data)
        kit.rename(args.output)
