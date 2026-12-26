"""Validate per-step RA2 argument counters and report observed repeat lower bounds."""
import json
from pathlib import Path
import sys


def summarize(lines, steps=110):
    total=[0]*10
    frame=0
    for line in lines:
        if not line.startswith('REUSE '):
            continue
        _,step,raw=line.split(' ',2)
        values=json.loads(raw)
        if int(step)!=frame or len(values)!=10 or any(type(n)!=int or n<0 for n in values):
            raise ValueError(f'bad sample at {frame}')
        calls,errors,loose,diff,evicted,strict,changed,replaced,cross,conflict=values
        if (errors or loose+evicted>calls or strict+replaced>calls or diff>loose or
                changed>strict or cross>loose or conflict>min(cross,diff) or diff-conflict>loose-cross):
            raise ValueError(f'inconsistent query counters at {frame}')
        total=[a+b for a,b in zip(total,values)]
        frame+=1
    if frame!=steps or not total[0]:
        raise ValueError(f'incomplete observation, got {frame} intervals')
    return dict(zip(('calls','errors','matched','changed','evicted','sameObjectMatched',
                     'sameObjectChanged','sameObjectEvicted','crossObject','crossObjectChanged'),total))


if __name__=='__main__':
    print(json.dumps(summarize(Path(sys.argv[1]).read_text().splitlines()),indent=2))
