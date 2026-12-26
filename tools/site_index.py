"""Generate the offline index for a trusted local site."""
from hashlib import sha256
import json
from pathlib import Path


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, sort_keys=True, ensure_ascii=False,
                               separators=(',', ':')) + '\n', encoding='utf-8')


def offline_index(output, index):
    """Pin the web shell and runtime files separately from the range store."""
    shell = [p for p in output.iterdir() if p.suffix in ('.mjs','.png','.html')]
    for game, profile in index.items():
        if 'config' not in profile:
            continue
        profile.pop('offline',None)
        config = output/profile['config']
        data = json.loads(config.read_bytes())
        code = (output/data['wasm']).parent
        paths = [*shell, config, *config.parent.glob('campaign/*.json'),
                 *(code/name for name in json.loads((code/'checksums.json').read_bytes())),
                 code/'checksums.json']
        if profile.get('workingSet') and (config.parent/'common.json').is_file():
            paths.append(config.parent/'common.json')
        paths.extend(sorted((output/'map-previews'/game).glob('*.png')))
        if data.get('menuClip'):
            paths.append(output/data['menuClip'])
        media = data.get('briefingMedia', {})
        if 'campaignModules' in data or 'resumeMissions' in data:
            raise ValueError('campaign-specific Wasm is not supported')
        for name in media.get('clips', {}).values():
            if not name.startswith('./') or '..' in Path(name).parts:
                raise ValueError('unexpected campaign file path')
            paths.append(output/name)
        paths = sorted(set(paths))
        files = {p.relative_to(output).as_posix():sha256(p.read_bytes()).hexdigest() for p in paths}
        objects = {**data['menu']['objects'], **media.get('archive', {}).get('objects', {})}
        size = sum(p.stat().st_size for p in paths) + sum(o['size'] for o in objects.values())
        path = output/('offline-'+game+'.json')
        write(path, dict(game=game, profile=profile, files=files))
        profile['offline'] = dict(digest=sha256(path.read_bytes()).hexdigest(), size=size)


def refresh_offline(root):
    index = json.loads((root/'versions.json').read_bytes())
    offline_index(root,index)
    for release in {p['release'] for p in index.values() if 'config' in p}:
        write(root/'releases'/release/'index.json',index)
    write(root/'versions.json',index)
