"""Reduce loopback logs into per-visit object ranges, without asset payloads."""
import argparse
import json
from pathlib import Path


def summarize(tree, log):
    visits=[]
    for line in log:
        request=json.loads(line)
        key=request['key']
        if key=='index.html':
            visits.append(dict(requests=0,bytes=0,ranges=[],objectBytes=0))
        if not visits:
            raise ValueError('start logging before navigation')
        visit=visits[-1]
        visit['requests']+=1
        visit['bytes']+=request['size']
        if key.startswith('profiles/') and key.endswith('/config.json'):
            if visit.get('config',key)!=key:
                raise ValueError('unexpected profile switch')
            if '..' in key.split('/'):
                raise ValueError('invalid path')
            visit['config']=key
        if key.startswith('objects/'):
            if 'config' not in visit:
                raise ValueError('asset requested before selecting a profile')
            digest=key.split('/')[-1]
            visit['ranges'].append([digest,request['start'],request['size']])
            visit['objectBytes']+=request['size']
    for visit in visits:
        config=json.loads((tree/visit['config']).read_bytes())
        menu=config['menu']
        for digest,start,size in visit['ranges']:
            obj=menu['objects'][digest]
            if start<0 or size<=0 or start+size>obj['size']:
                raise ValueError('outside object')
            if start%menu['blockSize'] or (size%menu['blockSize'] and start+size!=obj['size']):
                raise ValueError('unaligned range')
        visit['objectRequests']=len(visit['ranges'])
        visit['objectCount']=len({r[0] for r in visit['ranges']})
    return visits


if __name__ == '__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('tree',type=Path)
    p.add_argument('log',type=Path)
    args=p.parse_args()
    with args.log.open() as log:
        print(json.dumps(summarize(args.tree,log),separators=(',',':')))
