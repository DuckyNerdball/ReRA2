"""Translation coverage tests with synthetic function text and profile identity."""
from pathlib import Path
import json
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from aot import collect, save_trace
from direct import successors

with TemporaryDirectory() as tmp:
    root=Path(tmp)
    a,b=root/'a',root/'b'
    for c in a,b:
        c.mkdir()
        for name in ['meta.json','server.bin','pe.bin']:
            (c/name).write_bytes(b'fixture')
    (a/'cached').write_text(json.dumps([{'4':'recomp_call(c, 0x44u); recomp_jump(c, 0x10u);'},[]]))
    (a/'part.meta').write_text(json.dumps([{'16':'TAIL_FN(abcd)'},[]]))
    (b/'cached').write_text(json.dumps([{'68':'return;'},[]]))
    (b/'add.parts').write_text(json.dumps({'20':'TAIL_FN(10)'}))
    assert successors(collect(a))=={68,0xabcd}
    assert successors(collect(a,[b]))=={0xabcd}
    save_trace(b,root/'trace')
    assert collect(a,[root/'trace'])==collect(a,[b])
    (b/'conflict.parts').write_text(json.dumps({'4':'different'}))
    try:
        collect(a,[b])
    except ValueError as e:
        assert 'conflicting translation' in str(e)
    else:
        raise AssertionError('conflicting block accepted')
    (a/'pe.bin').write_bytes(b'other')
    for path in b,root/'trace':
        try:
            collect(a,[path])
        except ValueError as e:
            assert 'incompatible' in str(e)
        else:
            raise AssertionError('cross-version trace accepted')
print('direct targets and trace compatibility OK')

from direct import array_constructors
call=' '.join('/* 004b191f PUSH '+x+' */' for x in ('0x4b25e0','0x3','0xc','ESI'))+' /* 004b1929 CALL 0x40aed0 */'
assert list(array_constructors([call]))==[0x4b25e0]
assert not list(array_constructors([call.replace('0x40aed0','0x40aee0'),call.replace('0x4b25e0','EBX')]))
