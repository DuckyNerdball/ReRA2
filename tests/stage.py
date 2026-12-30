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

from scenarios import manifests, expand
with TemporaryDirectory() as d:
    root=Path(d)
    menu=dict(blockSize=4,objects={'a':dict(size=11)})
    paths={'all01t.map':[['a',0,8],['a',4,4]], 'all02s.map':[['a',4,7]]}
    for name,ranges in paths.items():
        write(root/('ra2-'+name+'.json'),dict(game='ra2',mission=name,wasm='abc',ranges=ranges))
    result=manifests(root,menu,'ra2','abc',paths)
    common=expand(menu,result['common.json']['ranges'])
    assert common=={('a',4)}
    for name, expected in paths.items():
        extra=expand(menu,result['campaign/'+name+'.json']['ranges'])
        assert not common & extra and common | extra == expand(menu,expected)
    for check in [lambda:manifests(root,menu,'ra2','old',paths),
                  lambda:expand(menu,[['a',1,8]]),lambda:expand(menu,[['a',0,12]])]:
        try:
            check()
        except ValueError:
            continue
        raise AssertionError('invalid trace accepted')

with TemporaryDirectory() as d:
    root=Path(d)
    for scenario,ranges in {'menu':[['a',0,4]],'score':[['a',4,7]]}.items():
        write(root/f'ra2-{scenario}.json',dict(game='ra2',scenario=scenario,wasm='abc',ranges=ranges))
    write(root/'ra2-all01t.map.json',dict(game='ra2',mission='all01t.map',wasm='abc',ranges=[['a',0,8]]))
    result=manifests(root,menu,'ra2','abc',['all01t.map'])
    assert result['common.json']['ranges']==[['a',4,4]]
    assert result['menu.json']['ranges']==[['a',0,4]]
    assert result['maps/flat-field.json']['ranges']==[['a',8,3]]

from stage import refresh_offline
with TemporaryDirectory() as d:
    root=Path(d)
    write(root/'versions.json',dict(ra2=dict(config='./config.json',release='test'),inspection={}))
    write(root/'builds/main/checksums.json',{})
    write(root/'config.json',dict(wasm='./builds/main/main.wasm',menu=dict(objects={'a':dict(size=12)}),
          campaignModules={'mission.map':'./builds/main/campaign.wasm'},
          briefingMedia=dict(clips={'620':'./opening.bin'},archive=dict(objects={'b':dict(size=31)}))))
    (root/'opening.bin').write_bytes(b'clip')
    try:
        refresh_offline(root)
    except ValueError as e:
        assert 'campaign-specific' in str(e)
    else:
        raise AssertionError('legacy module override accepted')
    config=json.loads((root/'config.json').read_bytes())
    del config['campaignModules']
    write(root/'config.json',config)
    refresh_offline(root)
    first=(root/'versions.json').read_bytes()
    refresh_offline(root)
    assert first==(root/'versions.json').read_bytes()==(root/'releases/test/index.json').read_bytes()
    pack=json.loads((root/'offline-ra2.json').read_bytes())
    assert 'offline' not in pack['profile']
    assert set(pack['files'])=={'builds/main/checksums.json','config.json','opening.bin'}
    assert json.loads(first)['ra2']['offline']['size']==43+sum((root/k).stat().st_size for k in pack['files'])

# Packed Bink spans have archive-relative offsets. An embedded signature is
# not another file, and truncation must not produce a playable index entry.
import struct
from campaign_clips import movies, is_radar
header=b'BIKi'+struct.pack('<10I',56,1,8,1,140,110,15,1,0,0)
clip=header+b'BIKi'+bytes(16)
assert is_radar(clip)
assert not is_radar(clip[:20]+struct.pack('<II',800,600)+clip[28:])
assert [(p,len(b)) for p,b in movies(b'pad'+clip+clip)]==[(3,64),(67,64)]
try:
    list(movies(clip[:-1]))
except ValueError:
    pass
else:
    raise AssertionError('truncated campaign movie accepted')
print('Campaign Bink archive offsets and lengths OK')
