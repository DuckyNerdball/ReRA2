"""Exercise release separation with synthetic data, no installed game required."""
from hashlib import sha256
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch


sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from source_site import TARGETS, assemble, relative, layout
from site_index import write, refresh_offline
from source_kit import export
from static_data import emit
from struct import pack_into
from source_build import build
from aot_audit import REQUIRED


def definitions(pcs):
    return ''.join(f'void fn_{pc:08x}(X86 *c) {{}}\n' for pc in pcs)


class SourceKit(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.stage = self.root / 'stage'
        self.data = self.root / 'data'
        self.site = self.root / 'site'
        self.wasm = self.root / 'wasm'
        self.wasm.mkdir()
        self.stage.mkdir()
        self.packages = {}
        versions = {}
        for game in ('ra2', 'yuri'):
            self.packages[game] = self.root / game
            for sub in ('', 'launcher'):
                src = self.packages[game] / sub / 'src'
                src.mkdir(parents=True)
                pcs = [1] if sub else REQUIRED[game]
                write(src/'manifest.json', {'blocks_1.cpp': pcs})
                (src/'blocks_1.cpp').write_text(definitions(pcs))
                (src/'main.cpp').write_text('{1, fn_00000001}')
                (src / 'ignored.dll').write_bytes(b'ignore me')
            files = {}
            config = dict(wasm=game+'.wasm', menu={'objects': {}})
            for key, (owner, launcher, _) in TARGETS.items():
                if owner != game:
                    continue
                path = 'launcher/debug.wasm' if launcher else key+'.wasm'
                name = game+'/'+path
                if key == game:
                    config['wasm'] = name
                (self.wasm / (key+'.wasm')).write_bytes(key.encode())
                files[name] = sha256(key.encode()).hexdigest()
            code = self.stage/game
            (code/'launcher').mkdir(parents=True)
            checks = {key.split('/',1)[1]: sha for key,sha in files.items()}
            for name in ('meta.json', 'launcher/meta.json'):
                write(code/name,dict(base=0x400000, imports={},server=dict(base=0x3000000,imports={})))
            for name in ('pe.bin','launcher/pe.bin','server.bin'):
                (code/name).write_bytes(b'Hello world\0'+bytes(244))
            for f in code.rglob('*'):
                if f.is_file():
                    checks[f.relative_to(code).as_posix()] = sha256(f.read_bytes()).hexdigest()
            write(code/'checksums.json',checks)
            for f in code.rglob('*'):
                if f.is_file():
                    files[f.relative_to(self.stage).as_posix()] = sha256(f.read_bytes()).hexdigest()
            cfg = game+'/config.json'
            body = json.dumps(config).encode()
            (self.stage / cfg).write_bytes(body)
            files[cfg] = sha256(body).hexdigest()
            manifest = json.dumps({'files': files}).encode()
            (self.stage / f'offline-{game}.json').write_bytes(manifest)
            versions[game] = dict(config=cfg, release='local', offline={'digest': sha256(manifest).hexdigest()})
        index = self.stage / 'releases/local/index.json'
        index.parent.mkdir(parents=True)
        index.write_text(json.dumps(versions))
        (self.stage / 'versions.json').write_bytes(index.read_bytes())
        (self.stage / 'obsolete.wasm').write_bytes(b'old')
        assemble(self.stage, self.data)

    def test_separate(self):
        kit = self.root / 'kit'
        export(kit, self.packages, self.data)
        self.assertEqual(set(json.loads((kit/'targets.json').read_text())), set(TARGETS))
        self.assertIn('Hello world', (kit/'static/ra2.inc').read_text())
        self.assertFalse(list(kit.rglob('*.bin')))
        for name in ('expand565.cpp', 'runtime.mjs', 'threads.mjs', 'rgb565.mjs'):
            self.assertTrue((kit/'web'/name).is_file())
        with self.assertRaisesRegex(ValueError, 'SIMD display'):
            assemble(self.data, self.site, self.wasm, simd_display=True)
        for folder in (kit, self.data):
            self.assertFalse(any(p.suffix in ('.wasm','.dll','.exe') or p.is_symlink() for p in folder.rglob('*')))
        assemble(self.data, self.site, self.wasm)
        self.assertEqual(len(list(self.site.rglob('*.wasm'))), 4)
        self.assertEqual(len(list(self.site.rglob('mounts.json'))), 2)
        with self.assertRaises(FileExistsError):
            assemble(self.data, self.site, self.wasm)

    def test_static_tables(self):
        buf = bytearray(512)
        base = 0x400000
        pack_into('<III', buf, 4, base+100, base+160, 0x12345678)
        buf[25:31] = b'scene\0'
        buf[44:54] = 'unit\0'.encode('utf-16-le')
        pack_into('<I', buf, 136, 256)
        pack_into('<IIHHHHII', buf, 256, 0, 0, 0, 0, 0, 1, 5, 24)
        pack_into('<IIII', buf, 280, 400, 12, 0, 0)
        path = self.root/'test.inc'
        records = emit(path, 'test', buf, dict(base=base, imports={base+12: 'test'}), {base+100})
        self.assertEqual(records['sha256'], sha256(buf).hexdigest())
        for key in ('directories', 'entries', 'resources', 'codePointers', 'dataPointers',
                    'importSlots', 'strings', 'wideStrings'):
            self.assertEqual(records['records'][key], 1)
        source = path.read_text()
        self.assertIn('u"unit"', source)
        self.assertIn('"scene"', source)
        self.assertIn('base + 0xa0', source)
        pack_into('<I', buf, 280, len(buf))
        with self.assertRaisesRegex(ValueError, 'outside region'):
            emit(path, 'test', buf, dict(base=base, imports={}), set())

    def test_no_fallback_to_program_images(self):
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        (kit/'static/server.inc').unlink()
        (kit/'server.bin').write_bytes(bytes(256))
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest') as compiler:
            with self.assertRaises(FileNotFoundError):
                build(self.root/'compiled', ['ra2'], 1)
            compiler.assert_not_called()

    def test_limit_inlining(self):
        for names,dev in [(['ra2'],False),(['yuri'],True)]:
            with self.assertRaisesRegex(ValueError, 'development build of ra2'):
                build(self.root/'invalid', names, 1, development=dev, limit_inlining=True)
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            self.assertEqual(kwargs['limit_inlining'], kwargs.get('fast_army', False))
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest):
            build(self.root/'compiled', TARGETS, 1, development=True, limit_inlining=True)

    def test_profile_names(self):
        with self.assertRaisesRegex(ValueError, 'function names require'):
            build(self.root/'invalid', TARGETS, 1, profile_names=True)
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            self.assertTrue(kwargs['profile_names'])
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest):
            build(self.root/'compiled', ['ra2'], 1, development=True, profile_names=True)

    def test_ra2_loop_overrides(self):
        for key in ('path_queries', 'audio'):
            for value in (True, False):
                for names, dev in ((['ra2'], False), (['yuri'], True), (['ra2-launcher'], True)):
                    with self.assertRaisesRegex(ValueError, 'development build of ra2'):
                        build(self.root/'invalid', names, 1, development=dev, **{key: value})
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            ra2 = src == kit/'src/ra2/main'
            self.assertEqual(kwargs['audio'], ra2 and audio)
            self.assertEqual(kwargs['path_queries'], ra2 and paths)
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest):
            for audio, paths in ((False, True), (True, False), (False, False)):
                build(self.root/'compiled', TARGETS, 1, development=True, audio=audio, path_queries=paths)

    def test_lookahead_requires_path_queries(self):
        for names, dev, paths in ((['ra2'],False,None), (['yuri'],True,None), (['ra2'],True,False)):
            with self.assertRaisesRegex(ValueError, 'movement lookahead'):
                build(self.root/'invalid', names, 1, development=dev, path_queries=paths, lookahead=True)

    def test_bulk_strings(self):
        for names, dev in ((['yuri'], False), (['ra2-launcher'], True)):
            with self.assertRaisesRegex(ValueError, 'bulk strings require'):
                build(self.root/'invalid', names, 1, development=dev, bulk=True)
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            self.assertEqual(kwargs['bulk'], src.name=='main')
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest):
            build(self.root/'compiled', TARGETS, 1, development=True, bulk=True)
        def scalar(src, dest, jobs, optimize, **kwargs):
            self.assertFalse(kwargs['bulk'])
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=scalar):
            build(self.root/'scalar', TARGETS, 1, development=True, bulk=False)

    def test_pixel_loops(self):
        for names, dev in ((['yuri'], False), (['ra2'], True), (['yuri-launcher'], True)):
            with self.assertRaisesRegex(ValueError, 'development build of yuri'):
                build(self.root/'invalid', names, 1, development=dev, pixels=True)
        kit = self.root/'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            yuri = src == kit/'src/yuri/main'
            self.assertEqual(kwargs['pixels'], yuri and pixels is not False)
            self.assertEqual(kwargs.get('fast_yuri', False), yuri)
            (dest/'debug.wasm').write_bytes(b'dev')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest):
            for pixels in (None, True, False):
                build(self.root/'compiled', TARGETS, 1, development=True, pixels=pixels)

    def test_default_display(self):
        kit = self.root / 'kit'
        export(kit, self.packages, self.data)
        def compile_guest(src, dest, jobs, optimize, **kwargs):
            game = src.parent.name
            launcher = src.name == 'launcher'
            self.assertEqual(kwargs['simd_display'], not launcher)
            self.assertEqual(kwargs['bulk'], not launcher)
            self.assertFalse(kwargs['render_probe'])
            self.assertFalse(kwargs['lookahead'])
            self.assertEqual(kwargs['audio'], game == 'ra2' and not launcher)
            self.assertEqual(kwargs['path_queries'], game == 'ra2' and not launcher)
            self.assertFalse(kwargs['profile_names'])
            self.assertFalse(kwargs['limit_inlining'])
            name = game + ('-launcher' if launcher else '') + '.wasm'
            (dest/'debug.wasm').write_bytes((self.wasm/name).read_bytes())
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_guest) as compiler:
            build(self.root/'compiled', TARGETS, 1)
            self.assertEqual(compiler.call_count,4)

    def test_local_expansion(self):
        version = json.loads((self.stage/'versions.json').read_bytes())
        version['mental-omega'] = {'omega': True}
        for path in ('versions.json','releases/local/index.json'):
            write(self.stage/path, version)
        mo = self.stage/'omega'
        (mo/'files').mkdir(parents=True)
        write(mo/'files.json', {'base': [['version', 0]], 'patch': [['version', 1]]})
        for name in ('meta.json','data.bin','license_ares.txt','debug.wasm','files/0.bin','files/1.bin'):
            (mo/name).write_bytes(name.encode())
        write(mo/'meta.json',dict(base=0x3100000,imports={}))
        (mo/'data.bin').write_bytes(bytes(256))
        write(mo/'checksums.json',{f.name: sha256(f.read_bytes()).hexdigest() for f in mo.iterdir() if f.is_file()})
        (mo/'unused.dll').touch()
        (mo/'src').mkdir()
        pcs = [1, 2, 1+0x5000000, *REQUIRED['yuri']]
        write(mo/'src/manifest.json', {'extension.cpp':[0x20520], 'extra.cpp':pcs})
        (mo/'src/extension.cpp').write_text(definitions([0x20520])+'{1,2},\nconst unsigned omegaCount=1;')
        (mo/'src/extra.cpp').write_text(definitions(pcs))
        kit = self.root/'kit'
        export(kit, self.packages, self.stage, mo)
        self.assertEqual((kit/'src/omega/main/license_ares.txt').read_bytes(), b'license_ares.txt')
        self.assertFalse(any(p.suffix in ('.bin','.wasm','.exe','.dll') for p in kit.rglob('*')))
        def compile_omega(src, dest, jobs, optimize, **kwargs):
            self.assertTrue(kwargs['bulk'])
            (dest/'debug.wasm').write_bytes(b'debug.wasm')
        with patch('source_build.ROOT',kit), patch('source_build.aot.compile_guest',side_effect=compile_omega):
            build(self.root/'compiled', ['omega'], 1)
        data = self.root/'local-data'
        assemble(self.stage, data)
        self.assertFalse(any(p.suffix in ('.wasm','.exe','.dll') for p in data.rglob('*')))
        (self.wasm/'omega.wasm').write_bytes(b'wrong')
        with self.assertRaisesRegex(ValueError, 'release mismatch'):
            assemble(data, self.site, self.wasm)
        (self.wasm/'omega.wasm').write_bytes(b'debug.wasm')
        assemble(data, self.site, self.wasm)
        self.assertEqual((self.site/'omega/files/1.bin').read_bytes(), b'files/1.bin')
        self.assertEqual((self.site/'omega/debug.wasm').read_bytes(), b'debug.wasm')
        (data/'omega/files/0.bin').write_bytes(b'corrupt')
        with self.assertRaisesRegex(ValueError, 'release mismatch'):
            assemble(data, self.root/'broken', self.wasm)

    def test_missing(self):
        (self.wasm/'ra2-launcher.wasm').unlink()
        with self.assertRaises(FileNotFoundError):
            assemble(self.data, self.site, self.wasm)
        self.assertFalse(self.site.exists())

    def test_corrupt(self):
        (self.wasm/'ra2.wasm').write_bytes(b'wrong')
        with self.assertRaises(ValueError):
            assemble(self.data, self.site, self.wasm)
        self.assertFalse(self.site.exists())

    def test_development(self):
        # Only changed modules may diverge. Re-key the changed game alone,
        # even if the launcher is the only file that changed.
        versions = {}
        module = b'\0asm\1\0\0\0'
        for game in ('ra2', 'yuri'):
            build = ('1' if game == 'ra2' else '2') * 64
            cfg = f'profiles/{game}/{build}/config.json'
            code = self.data/'builds'/build
            checks = {name: sha256(module).hexdigest()
                      for name in (game+'.wasm', 'launcher/debug.wasm')}
            write(code/'checksums.json', checks)
            for name in checks:
                path = code/name
                path.parent.mkdir(exist_ok=True)
                path.write_bytes(module)
            for suffix in ('', '-launcher'):
                (self.wasm/(game+suffix+'.wasm')).write_bytes(module)
            saves = dict(content='c'*64, build='d'*64)
            write(self.data/cfg, dict(wasm=f'./builds/{build}/{game}.wasm',
                                     menu=dict(objects={}), saves=saves))
            versions[game] = dict(config=cfg, release='local', saves=saves, workingSet=checks[game+'.wasm'])
            write((self.data/cfg).with_name('common.json'), dict(wasm=checks[game+'.wasm'], ranges=[]))
        write(self.data/'versions.json', versions)
        refresh_offline(self.data)
        before = json.loads((self.data/'versions.json').read_bytes())
        launcher = self.wasm/'ra2-launcher.wasm'
        launcher.write_bytes(b'bad')
        with self.assertRaisesRegex(ValueError, 'Wasm header'):
            assemble(self.data, self.site, self.wasm, development=True)
        launcher.write_bytes(module+b'\0\1\0')
        assemble(self.data, self.site, self.wasm, development=True)
        after = json.loads((self.site/'versions.json').read_bytes())
        self.assertEqual(before['yuri'], after['yuri'])
        self.assertNotIn('workingSet', after['ra2'])
        self.assertFalse((self.site/after['ra2']['config']).with_name('common.json').exists())
        self.assertTrue((self.site/after['yuri']['config']).with_name('common.json').is_file())
        self.assertNotEqual(before['ra2']['saves'], after['ra2']['saves'])
        self.assertFalse((self.site/before['ra2']['config']).exists())
        self.assertEqual(len(layout(self.site)[1]), 4)
        display = self.root/'display'
        assemble(self.data, display, self.wasm, development=True, simd_display=True)
        for game in ('ra2', 'yuri'):
            files=json.loads((display/f'offline-{game}.json').read_bytes())['files']
            for name in ('runtime.mjs', 'threads.mjs', 'rgb565.mjs'):
                self.assertEqual(files[name], sha256((display/name).read_bytes()).hexdigest())
        (self.data/before['ra2']['config']).write_bytes(b'{}')
        with self.assertRaises(ValueError):
            assemble(self.data, self.root/'invalid', self.wasm, development=True)

    def test_paths(self):
        for bad in ('../a', '/a', 'x/../../a', ''):
            with self.assertRaises(ValueError):
                relative(bad)


if __name__ == '__main__':
    unittest.main()
