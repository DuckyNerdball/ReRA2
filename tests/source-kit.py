"""Exercise release separation with synthetic data, no installed game required."""
from hashlib import sha256
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from source_site import TARGETS, assemble, relative
from source_kit import export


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
                (src / 'manifest.json').write_text('{"blocks_1.cpp":[1]}')
                (src / 'blocks_1.cpp').write_text('// source')
                (src / 'main.cpp').write_text('// main')
                (src / 'ignored.dll').write_bytes(b'ignore me')
            files = {}
            config = dict(wasm=game+'.wasm', campaignModules={}, menu={'objects': {}})
            for key, (owner, launcher, _) in TARGETS.items():
                if owner != game:
                    continue
                path = 'launcher/debug.wasm' if launcher else key+'.wasm'
                name = game+'/'+path
                if key == game:
                    config['wasm'] = name
                elif not launcher:
                    config['campaignModules'][key+'.map'] = name
                (self.wasm / (key+'.wasm')).write_bytes(key.encode())
                files[name] = sha256(key.encode()).hexdigest()
            cfg = game+'/config.json'
            (self.stage / game).mkdir()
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
        for folder in (kit, self.data):
            self.assertFalse(any(p.suffix in ('.wasm','.dll','.exe') or p.is_symlink() for p in folder.rglob('*')))
        assemble(self.data, self.site, self.wasm)
        self.assertEqual(len(list(self.site.rglob('*.wasm'))), 7)
        self.assertEqual(len(list(self.site.rglob('mounts.json'))), 2)
        with self.assertRaises(FileExistsError):
            assemble(self.data, self.site, self.wasm)

    def test_missing(self):
        (self.wasm/'ra2-launcher.wasm').unlink()
        with self.assertRaises(FileNotFoundError):
            assemble(self.data, self.site, self.wasm)
        self.assertFalse(self.site.exists())

    def test_corrupt(self):
        (self.wasm/'sov01t.wasm').write_bytes(b'wrong')
        with self.assertRaises(ValueError):
            assemble(self.data, self.site, self.wasm)
        self.assertFalse(self.site.exists())

    def test_paths(self):
        for bad in ('../a', '/a', 'x/../../a', ''):
            with self.assertRaises(ValueError):
                relative(bad)


if __name__ == '__main__':
    unittest.main()
