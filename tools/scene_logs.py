"""Bind completed Chrome menu and staged score probes to their exact Wasm."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from menu_trace import summarize
from scenarios import expand
from stage import write


def record(tree, log, scores, dest):
    visits = summarize(tree,log)
    versions = json.loads((tree/'versions.json').read_bytes())
    seen = set()
    for row in scores:
        game = row['game']
        path = tree/versions[game]['config']
        config = json.loads(path.read_bytes())
        wasm = sha256((tree/config['wasm']).read_bytes()).hexdigest()
        if row['wasm'] != wasm or row['mode'] != 'score' or not row['score']['frame']:
            raise ValueError('missing matching score probe')
        score = (dest/f'{game}-score.jsonl').read_bytes()
        if sha256(score).hexdigest() != row['cold']['log']:
            raise ValueError('changed score log')
        selected = [v for v in visits if tree/v['config']==path]
        if not selected or not selected[0]['ranges']:
            raise ValueError('missing cold menu')
        for scene, ranges in [('score',list(map(json.loads,score.splitlines()))),('menu',selected[0]['ranges'])]:
            expand(config['menu'],ranges)
            write(dest/f'{game}-{scene}.json',dict(game=game,scenario=scene,wasm=wasm,ranges=ranges))
        seen.add(game)
    if seen != {'ra2','yuri'}:
        raise ValueError('expected both profiles')
    return visits


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('tree','menu','scores','dest'):
        parser.add_argument(name,type=Path)
    args=parser.parse_args()
    with args.menu.open() as log:
        visits=record(args.tree,log,json.loads(args.scores.read_bytes()),args.dest)
    for visit in visits:
        del visit['ranges']
    print(json.dumps(visits,indent=2))
