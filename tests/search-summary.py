"""Summarize complete fixed-clock Chrome SOV01T timed search logs."""
from collections import Counter
import json
from pathlib import Path
import sys


def check_cost(stats):
    # performance.now() can quantize individual samples to zero. Subtract
    # the average empty interval only after pooling the entire window.
    count=stats['checks']
    real=stats['realCount']
    empty=stats['emptyCount']
    if min(real,empty)<=0 or real+empty>count:
        raise ValueError('invalid check sample counts')
    baseline=stats['emptyMs']/empty
    per_check=stats['realMs']/real-baseline
    return count*per_check,per_check*1e6,baseline*1e6


def origin_summary(group):
    totals={}
    requests=any('hasPath' in stats for row in group for ages in row.get('origins',{}).values()
                 for stats in ages.values())
    for row in group:
        observed=Counter()
        for caller,groups in row.get('origins',{}).items():
            for age,stats in groups.items():
                if age not in ('same','eight','recent','other') or not (
                    0<=stats['changed']<=stats['calls'] and 0<=stats['retry']<=stats['calls']):
                    raise ValueError('invalid origin counters')
                if requests:
                    for key in ('hasPath','offset','flagged','newState','newCaller'):
                        if not 0<=stats[key]<=stats['calls'] or (age=='other' and
                                key in ('newState','newCaller') and stats[key]):
                            raise ValueError(f'inconsistent request field {key}')
                observed.update(stats)
                totals.setdefault((caller,age),Counter()).update(stats)
        for name in ('ms','expanded','calls'):
            expected=row['success'][name]+row['failure'][name]
            if abs(observed[name]-expected)>0.01:
                raise ValueError(f"origin {name} mismatch at {row['frame']}")
        if observed['success']!=row['success']['calls']:
            raise ValueError('origin result mismatch')
    for key,stats in sorted(totals.items(),key=lambda item:-item[1]['ms']):
        print(*key,{k:round(v,1) for k,v in stats.items()})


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
        pooled=Counter()
        print(label,len(group),'steps',round(wasm,1),'Wasm ms')
        for key in ('success','failure'):
            stats=Counter()
            for row in group:
                stats.update(row[key])
            total+=stats['ms']
            pooled.update(stats)
            print(key,{k:round(v,1) for k,v in stats.items()})
        if any('origins' in event for event in events):
            origin_summary(group)
        if pooled['checks']:
            measured=0
            sections={'checks':pooled}
            for key in ('cost','insert'):
                parts=Counter()
                for row in group:
                    parts.update(row.get('components',{}).get(key,{}))
                if parts['checks']:
                    sections[key]=parts
            for name,section in sections.items():
                ms,ns,overhead=check_cost(section)
                measured+=ms
                print(name,section['checks'],'estimated ms',round(ms,1),
                  'ns/check',round(ns,1),'empty ns',round(overhead,1),
                  'search %',round(100*ms/total,2))
            print('other search ms',round(total-measured,1))
        print('search share',round(total/wasm*100,2),'%, remaining ms/step',round((wasm-total)/len(group),2))


if __name__=='__main__':
    summarize(Path(sys.argv[1]))
