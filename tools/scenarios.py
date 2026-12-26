"""Factor observed cold campaign transfers into common and per-opening ranges."""
import json
import re
from pathlib import Path


def expand(menu, ranges):
    blocks = set()
    step = menu['blockSize']
    for digest, start, size in ranges:
        limit = menu['objects'][digest]['size']
        end = start + size
        if (type(start) is not int or type(size) is not int or start < 0 or size <= 0
                or start % step or end > limit or (end != limit and end % step)):
            raise ValueError('invalid trace range')
        blocks.update((digest, pos) for pos in range(start, end, step))
    return blocks


def compact(menu, blocks):
    result = []
    for digest, pos in sorted(blocks):
        size = min(menu['blockSize'], menu['objects'][digest]['size'] - pos)
        if result and result[-1][0] == digest and sum(result[-1][1:]) == pos:
            result[-1][2] += size
        else:
            result.append([digest, pos, size])
    return result


def manifests(directory, menu, game, wasm, missions):
    scenes = {}
    for name in missions:
        if not re.fullmatch(r'(?:all|sov|trn)[0-9]{2}[a-z]+\.map', name):
            raise ValueError('invalid mission')
        trace = json.loads((Path(directory)/f'{game}-{name}.json').read_bytes())
        if (trace['game'], trace['wasm'], trace['mission']) != (game, wasm, name):
            raise ValueError('trace identity mismatch')
        scenes[name] = expand(menu, trace['ranges'])
        if not scenes[name]:
            raise ValueError('empty cold trace')
    for scenario in ('menu','score'):
        path = Path(directory)/f'{game}-{scenario}.json'
        if not path.exists():
            continue
        trace = json.loads(path.read_bytes())
        if (trace['game'],trace['wasm'],trace['scenario']) != (game,wasm,scenario):
            raise ValueError('other scenario identity mismatch')
        scenes[scenario] = expand(menu,trace['ranges'])
        if not scenes[scenario]:
            raise ValueError('empty scenario')
    menu_blocks = scenes.pop('menu',None)
    if not scenes:
        return {}
    common = set.intersection(*scenes.values()) if len(scenes)>1 else set()
    result = {'common.json':dict(wasm=wasm, scope='scenario', ranges=compact(menu,common))}
    if menu_blocks:
        result['menu.json'] = dict(wasm=wasm,ranges=compact(menu,menu_blocks))
    if 'score' in scenes:
        result['maps/flat-field.json'] = dict(wasm=wasm,depends=['../common.json'],
                                              ranges=compact(menu,scenes.pop('score')-common))
        result['maps/index.json'] = dict(localFixture='flat-field.json')
    for name, blocks in scenes.items():
        result['campaign/'+name+'.json'] = dict(mission=name, wasm=wasm, depends=['../common.json'],
                                               ranges=compact(menu, blocks-common))
    return result
