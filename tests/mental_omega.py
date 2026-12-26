"""Synthetic offline inventory checks, no real installation required."""
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools'))
import mental_omega as mo


def check(root):
    base, update = root/'base', root/'patch'
    for name in ('base', 'patch', 'private', 'profiles', 'docs/plan'):
        (root/name).mkdir(parents=True)
    checksum = 'a'*64
    (root/'docs/plan/assets.csv').write_text('source,file,bytes,sha256\n'+''.join(
        f'yuri,{name},5,{checksum}\n' for name in mo.YURI))
    inventory = dict(files={name:dict(bytes=5, sha256=checksum) for name in mo.YURI},
                     meta=dict(pe_versions={'gamemd.exe':'1.0.1.1'}, programs={'gamemd.exe':checksum}))
    (root/'private/yuri.json').write_text(json.dumps(inventory))
    profile = dict(game='yuri', executable='gamemd.exe', sha256=checksum,
                   menu_version='1.001', pe_version='1.0.1.1')
    (root/'profiles/yuri.json').write_text(json.dumps(profile))
    # MD5("abc") bytes 90 01 50 98 3c d2 4f b0 d6 96 3f 7d 28 e1 7f 72.
    spec = '=14418015260210791762141506312540225127114,0\n'
    entry = 'INI\\Example.ini'+spec
    header = '[DTA]\nVersion=3.3.6\n[FileVersions]\n'
    (base/'version').write_text(header.replace('3.3.6', 'MO 3.3.0')+entry)
    (base/'ini').mkdir()
    (base/'ini/example.ini').write_bytes(b'abc')
    (update/'version').write_text(header+entry*2+'Ares.dll'+spec+'song.wma'+spec)
    (update/'Ares.dll').write_bytes(b'abc')
    (update/'song.wma').touch()
    assert mo.audit(update, root=root)['missing'] == ['ini/example.ini']
    original = Path.open
    def guarded(path, *args, **kwargs):
        assert path.suffix != '.wma'
        return original(path, *args, **kwargs)
    with patch.object(Path, 'open', guarded):
        report = mo.audit(update, base, root)
    summary = report['summary']
    assert summary['yuri']['profile_match'] and not summary['runnable']
    assert summary['counts'] == dict(match=2, unchecked_audio=1), summary
    assert summary['duplicates'] == {'ini/example.ini':1}
    (update/'INI').mkdir()
    (update/'INI/Example.ini').write_bytes(b'x'*1024)
    profile['sha256'] = 'f'*64
    (root/'profiles/yuri.json').write_text(json.dumps(profile))
    report = mo.audit(update, base, root)
    assert report['mismatches'] == ['ini/example.ini']
    assert not report['files']['ini/example.ini']['size_match']
    assert not report['summary']['yuri']['profile_match']
    for bad in ('../test'+spec, entry+entry.replace(',0', ',1')):
        (update/'version').write_text(header+bad)
        try:
            mo.audit(update, base, root)
        except ValueError:
            continue
        raise AssertionError(bad)


with TemporaryDirectory() as folder:
    check(Path(folder))
print('Mental Omega inventory OK')
