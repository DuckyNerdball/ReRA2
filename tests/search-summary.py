"""Summarize complete fixed-clock Chrome SOV01T timed search logs."""
from collections import Counter
import json
from pathlib import Path
import sys


def summarize(path):
    lines=path.read_text().splitlines()
    events=[json.loads(line[7:]) for line in lines if line.startswith('SEARCH ')]
    if [event['frame'] for event in events]!=list(range(110)):
        raise ValueError('expected exactly 110 consecutive observations')
    cost,=[json.loads(line.split(' ',2)[2]) for line in lines if line.startswith('COST movement ')]
    drain,=[int(line.split()[1]) for line in lines if line.startswith('DRAIN ')]
    move=events[drain:]
    if drain!=2 or abs(sum(row['wasmMs'] for row in move)-cost['wasmMs'])>1:
        raise ValueError('timing intervals do not match movement window')
    for row in move:
        if not 0<=row['success']['ms']+row['failure']['ms']<=row['wasmMs']+0.01:
            raise ValueError('invalid search duration')
    for label,group in [('movement',move),('periodic',[r for r in move if r['frame']%8==2]),
                        ('other',[r for r in move if r['frame']%8!=2])]:
        wasm=sum(r['wasmMs'] for r in group)
        total=0
        print(label,len(group),'steps',round(wasm,1),'Wasm ms')
        for key in ('success','failure'):
            stats=Counter()
            for row in group:
                stats.update(row[key])
            total+=stats['ms']
            print(key,{k:round(v,1) for k,v in stats.items()})
        print('search share',round(total/wasm*100,2),'%, remaining ms/step',round((wasm-total)/len(group),2))


if __name__=='__main__':
    summarize(Path(sys.argv[1]))
