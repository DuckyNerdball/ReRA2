"""Local fixtures only. No original assets or network needed."""
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from stage import BLOCK,blob,stage,write
from menu_trace import summarize

with TemporaryDirectory() as d:
    out=Path(d)
    data=b'A'*BLOCK+b'BC'
    digest=sha256(data).hexdigest()
    for _ in range(2):
        obj=blob(BytesIO(data),[[0,len(data)]],len(data),digest,out)
        assert obj['blocks']==[sha256(data[:BLOCK]).hexdigest(),sha256(b'BC').hexdigest()]
    assert len(list(out.rglob(digest)))==1
    for other in (data[:-1],data[:-1]+b'D'):
        try:
            blob(BytesIO(other),[[0,len(data)]],len(data),digest,out)
        except ValueError:
            continue
        raise AssertionError('invalid data accepted')
    key='profiles/ra2/fixture/config.json'
    write(out/key,dict(menu=dict(objects={digest:obj},blockSize=BLOCK)))
    def event(key,start=0,size=1):
        return json.dumps(dict(key=key,start=start,size=size))
    visit=[event('index.html'),event(key)]
    a,b=summarize(out,[*visit,event('objects/sha256/'+digest[:2]+'/'+digest,BLOCK,2),*visit])
    assert a['objectBytes']==2 and not b['objectRequests']
    for dest in (out,out/'bad'):
        try:
            stage([],dest,'test')
        except ValueError:
            continue
        raise AssertionError('empty release accepted')
    assert not (out/'bad').exists()
print('stage, deduplication, digest rejection and visit accounting OK')

from stage import verified_missions
row=dict(game='ra2',wasm='abc',mission='all02s.map',passed=True,events=['dialog:148'],firstTick=1,lastTick=11)
def available(*rows):
    return verified_missions('ra2','abc',rows,{'maps01.mix'})
assert available(row,row)==['all02s.map']
for change in [dict(game='yuri'),dict(wasm='old'),dict(lastTick=1),dict(events=[]),dict(mission='sov01t.map')]:
    assert not available(dict(row,**change))
assert not available(dict(row,passed=False),row)
