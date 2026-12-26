"""Attribute non-search time by guest thread and identify plausible callers."""
from collections import Counter
import json
import math
from pathlib import Path
import re
import sys


def calls(root):
    # Multiple translations may contain the same CALL. Only identify a
    # stack value when a translated call actually pushes that return PC.
    pattern = re.compile(rb'/\* ([0-9a-f]{8}) CALL (.*?) \*/\s+(?:uint32_t t_ = [^;]+;\s+)?c->r\[4\] -= 4; wr32\(c->r\[4\], 0x([0-9a-f]+)u\);')
    return {int(ret,16): (pc.decode(),op.decode())
            for file in root.glob('blocks_*.cpp')
            for pc,op,ret in pattern.findall(file.read_bytes())}


def summarize(path, kit):
    rows=[json.loads(line[7:]) for line in path.read_text().splitlines() if line.startswith('SEARCH ')]
    if [row['frame'] for row in rows]!=list(range(110)):
        raise ValueError('expected 110 consecutive steps')
    for row in rows:
        ms=row['success']['ms']+row['failure']['ms']+sum(row['outside']['threads'].values())
        if not math.isclose(ms,row['wasmMs'],abs_tol=0.001):
            raise ValueError('unattributed time')
    by_address=calls(kit/'src/ra2/main')
    for index,profile in enumerate(rows[-1]['outside']['profiles']):
        group=[r for r in rows[2:] if (r['frame']%8==2)==bool(index)]
        totals=Counter()
        for r in group:
            totals.update(r['outside']['threads'])
        print('periodic' if index else 'other',len(group),'steps')
        for thread,ms in totals.most_common():
            b=profile.get(thread,{'samples':0,'exits':[],'callers':[]})
            print('thread',thread,round(ms,1),'ms',round(ms/len(group),2),'ms/step',b['samples'],'samples')
            print('exits',b['exits'][:8])
            if b.get('cellReturns'):
                hits=[(addr,n,*by_address[int(addr,16)]) for addr,n in b['cellReturns']
                      if int(addr,16) in by_address and by_address[int(addr,16)][1]=='0x548070']
                print('cell lookup direct returns',hits[:10])
            verified=[(addr,n,*by_address[int(addr,16)]) for addr,n in b['callers'] if int(addr,16) in by_address]
            for caller in verified[:12]:
                print(' ',*caller)


if __name__=='__main__':
    summarize(Path(sys.argv[1]),Path(sys.argv[2]))
