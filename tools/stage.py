"""Assemble a private static test tree, without contacting Cloudflare."""
import argparse
from scenarios import manifests
import csv
from hashlib import sha256
import json
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
BLOCK = 256 * 1024


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, sort_keys=True, ensure_ascii=False,
                               separators=(',', ':')) + '\n', encoding='utf-8')


def blob(source, ranges, size, digest, output):
    if not re.fullmatch('[a-f0-9]{64}', digest):
        raise ValueError('invalid digest')
    if len(ranges) != 1:
        raise ValueError('expected one packed extent')
    start, end = ranges[0]
    if not (0 <= start <= end and end-start == size):
        raise ValueError('wrong asset extent')
    path = output / 'objects' / 'sha256' / digest[:2] / digest
    path.parent.mkdir(parents=True, exist_ok=True)
    total, blocks = sha256(), []
    source.seek(start)
    dest = None if path.exists() else path.open('xb')
    try:
        for offset in range(0, size, BLOCK):
            chunk = source.read(min(BLOCK, size-offset))
            if len(chunk) != min(BLOCK, size-offset):
                raise ValueError('truncated asset')
            total.update(chunk)
            blocks.append(sha256(chunk).hexdigest())
            if dest:
                dest.write(chunk)
        if total.hexdigest() != digest:
            raise ValueError('asset hash mismatch: ' + digest)
    finally:
        if dest:
            dest.close()
    return dict(size=size, blocks=blocks)


def verified_missions(game, wasm, evidence, mounted):
    # Only expose openings tested on this exact translation. A failing repeat
    # supersedes a success, regardless of log ordering.
    results = {}
    for row in evidence:
        if row['game'] != game or row['wasm'] != wasm:
            continue
        name = row['mission']
        archive = 'mapsmd03.mix' if game == 'yuri' else (
            'maps02.mix' if name.startswith('sov') else 'maps01.mix')
        first, last = row.get('firstTick'), row.get('lastTick')
        events = row.get('events', [])
        direct = any('verified-difficulty:'+str(d) in events and
                     'battle:'+{'all':'ALL1','sov':'SOV1','trn':'TUT1'}.get(name[:3],'?')+':'+str(d) in events
                     for d in range(3)) and not any(e in events for e in ('dialog:226','dialog:256','dialog:148'))
        results[name] = (results.get(name, True) and archive in mounted
                         and row.get('passed') is True and (direct or 'dialog:148' in events)
                         and type(first) is int and type(last) is int and 0 <= first < last)
    return sorted(name for name, ok in results.items() if ok)


def previous_openings(base, package, game, evidence, mounted, wasm):
    """Keep the comparison separate from exact-build opening evidence."""
    for name in ('mount.json','meta.json','pe.bin','server.bin','launcher/debug.wasm',
                 'launcher/meta.json','launcher/pe.bin'):
        if (base/name).read_bytes() != (package/name).read_bytes():
            raise ValueError('callback patch changed '+name)
    before, after = (json.loads((p/'src/manifest.json').read_bytes()) for p in (base, package))
    added = after.keys() - before.keys()
    if not before.keys() <= after.keys() or (game=='ra2' and not added):
        raise ValueError('expected an additive callback patch')
    if game=='yuri' and added:
        selection='blocks_004ac2b0_callback.cpp'
        if added!={selection} or 0x4ac2b0 not in after[selection]:
            raise ValueError('unexpected Yuri selection patch')
    for name, pcs in before.items():
        if (after[name] != pcs or
            (base/'src'/name).read_bytes() != (package/'src'/name).read_bytes()):
            raise ValueError('callback patch changed '+name)
    old = sha256((base/'debug.wasm').read_bytes()).hexdigest()
    tested = {r['mission'] for r in evidence if r['game']==game and r['wasm']==wasm}
    prior = set(verified_missions(game,old,evidence,mounted))-tested
    return dict(wasm=old, missions=sorted(prior))


def build_profile(package, output, release, catalogue, index, include_video, evidence, traces, callback_base=None):
    mount = json.loads((package/'mount.json').read_bytes())
    game = mount['game']
    if game not in ('ra2', 'yuri') or game in index or mount['image'] != 'assets.bin':
        raise ValueError('expected independent AOT packages')
    modules = ['meta.json', 'pe.bin', 'debug.wasm']
    files = modules + ['launcher/'+name for name in modules] + ['server.bin']
    for prefix in ('', 'launcher/'):
        meta = json.loads((package/prefix/'meta.json').read_bytes())
        if meta['game'] != game or bool(meta['launcher']) != bool(prefix):
            raise ValueError('package mismatch')
    hashes = {name:sha256((package/name).read_bytes()).hexdigest() for name in files}
    build = sha256(json.dumps(hashes, sort_keys=True).encode()).hexdigest()
    code = output/'builds'/build
    profile = output/'profiles'/game/build
    for name in files:
        dest = code/(game+'.wasm' if name == 'debug.wasm' else name)
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(package/name, dest)
    write(code/'checksums.json', {(game+'.wasm' if n=='debug.wasm' else n):v for n,v in hashes.items()})
    objects, mounts = {}, []
    with (package/'assets.bin').open('rb') as source:
        source.seek(512)
        boot = source.read(512)
        volume = dict(serial=int.from_bytes(boot[39:43], 'little'),
                      label=boot[43:54].decode('ascii').rstrip(), sectors=boot[13])
        for name, ranges in mount['entries'].items():
            spec = catalogue.get((game,name)) or catalogue.get(('shared',name))
            if not spec or spec['candidate_group'] == 'build-review':
                continue
            if spec['candidate_group'] == 'video' and not include_video:
                continue
            if name != 'conquermd.dat' and (Path(name).name != name or Path(name).suffix.lower() not in {
                    '.mix','.mmx','.yrm','.yro','.fnt','.csf','.txt','.lcf','.tlb'}):
                raise ValueError('unreviewed file type: '+name)
            digest, size = spec['sha256'], int(spec['bytes'])
            objects[digest] = blob(source,ranges,size,digest,output)
            mounts.append(dict(path=name,size=size,digest=digest))
    required = {'language.mix','ra2.mix'} | ({'ra2md.mix','langmd.mix','conquermd.dat'} if game=='yuri' else set())
    if not required.issubset(m['path'] for m in mounts):
        raise ValueError('missing core packages')
    if include_video:
        clips = {'movies01.mix','movies02.mix'} if game=='ra2' else {'movmd03.mix'}
        if not clips.issubset(m['path'] for m in mounts):
            raise ValueError('capture this profile with MEDIA=video first')
    menu = dict(blockSize=BLOCK, objects=objects, mounts=mounts)
    write(profile/'mounts.json',menu)
    content = sha256(json.dumps(sorted((m['path'],m['digest']) for m in mounts)).encode()).hexdigest()
    compatibility = sha256(f'{game}/{release}/{build}/{content}'.encode()).hexdigest()
    # Internal Version in the validated retail campaign save streams.
    saves = dict(build=compatibility, content=content, engine={'ra2':166092, 'yuri':178328}[game])
    config = dict(menu=menu, profile=game, release=release, volume=volume, saves=saves,
                  wasm=f'./builds/{build}/{game}.wasm')
    write(profile/'config.json',config)
    index[game] = dict(config=f'./profiles/{game}/{build}/config.json',release=release,saves=saves)
    missions = verified_missions(game, hashes['debug.wasm'], evidence, {m['path'] for m in mounts})
    if missions:
        from briefings import retail
        index[game]['briefings'] = retail(package, game)
        index[game]['campaign'] = missions
        if callback_base:
            index[game]['previousOpenings'] = previous_openings(callback_base,package,game,evidence,
                                                               {m['path'] for m in mounts},hashes['debug.wasm'])
        if traces:
            index[game]["workingSet"] = hashes["debug.wasm"]
            for path, data in manifests(traces, menu, game, hashes['debug.wasm'], missions).items():
                write(profile/path, data)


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
        paths.extend(sorted((output/'map-previews'/game).glob('*.png')))
        if data.get('menuClip'):
            paths.append(output/data['menuClip'])
        media = data.get('briefingMedia', {})
        for name in [*data.get('campaignModules', {}).values(), *media.get('clips', {}).values()]:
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


def stage(packages, dest, release, include_video=False, evidence=(), traces=None, callback_base=None, yuri_base=None, mo_dirs=None, menu_clip=None, previews=None, sov01_module=None):
    if dest.exists() or not re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_-]{0,63}', release):
        raise ValueError('use a new destination and simple release identifier')
    with (ROOT/'docs/plan/assets.csv').open() as source:
        catalogue = {(r['source'],r['file']):r for r in csv.DictReader(source)}
    dest.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=dest.parent) as work:
        output = Path(work)/'tree'
        index = {}
        for p in packages:
            base = yuri_base if json.loads((p/'mount.json').read_bytes())['game']=='yuri' else callback_base
            build_profile(p,output,release,catalogue,index,include_video,evidence,traces,base)
        if not index:
            raise ValueError('empty release')
        for src in [ROOT/'web/index.html', *sorted((ROOT/'web').glob('*.mjs')), *sorted((ROOT/'web').glob('cover-*.png'))]:
            if not src.name.startswith('.'):
                shutil.copyfile(src, output/src.name)
        if previews:
            for game in index:
                target=output/'map-previews'/game
                target.mkdir(parents=True)
                for picture in (previews/game).glob('*.png'):
                    if picture.stem.isdecimal():
                        shutil.copyfile(picture,target/picture.name)
        if menu_clip:
            if 'yuri' not in index or menu_clip.read_bytes()[:4]!=bytes.fromhex('1a45dfa3'):
                raise ValueError('Expected a local Yuri WebM menu clip')
            shutil.copyfile(menu_clip,output/'menu-yuri.bin')
            path=output/index['yuri']['config']
            config=json.loads(path.read_bytes())
            config['menuClip']='./menu-yuri.bin'
            write(path,config)
        if sov01_module:
            path = output/index['ra2']['config']
            config = json.loads(path.read_bytes())
            code = Path(config['wasm']).parent
            if (sov01_module.parent/'meta.json').read_bytes() != (output/code/'meta.json').read_bytes():
                raise ValueError('SOV01 module metadata mismatch')
            data = sov01_module.read_bytes()
            if not data.startswith(b'\0asm\x01\0\0\0'):
                raise ValueError('Expected SOV01 WebAssembly module')
            target = code/('sov01t-'+sha256(data).hexdigest()+'.wasm')
            (output/target).write_bytes(data)
            config.setdefault('campaignModules',{})['sov01t.map']='./'+target.as_posix()
            config['resumeMissions']=['sov01t.map']
            write(path,config)
        offline_index(output,index)
        if mo_dirs:
            from mental_omega import audit
            base_dir, patch_dir = mo_dirs
            summary = audit(patch_dir, base_dir)['summary']
            if (summary['base_version'] != '3.3.0' or
                    summary['resources']['status'] != 'listed_non_audio_checked' or
                    summary['counts'] != {'match':1445, 'unchecked_audio':4} or
                    set(summary['unlisted_base_mix_bytes']) != {'expandmo95.mix','expandmo96.mix'} or
                    any(v != 'match' for v in summary['extensions']['files'].values())):
                raise ValueError('Unexpected MO inventory. Check tools/mental_omega.py results.')
            # Diagnostic only. No guest config, native executable or resource paths.
            from briefings import omega
            index['mental-omega'] = dict(catalog=omega(patch_dir), inspection=dict(version=summary['version'],
                verified=summary['counts']['match'], sizeOnly=summary['counts']['unchecked_audio']))
        write(output/'versions.json',index)
        write(output/'releases'/release/'index.json',index)
        output.rename(dest)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('dest',type=Path)
    p.add_argument('packages',nargs='+',type=Path)
    p.add_argument('--release',required=True)
    p.add_argument('--video',action='store_true')
    p.add_argument('--evidence', type=Path, action='append', default=[],
                   help='JSON lines produced by tests/campaign-batch.mjs')
    p.add_argument('--traces',type=Path,help='directory of cold staged campaign traces')
    p.add_argument('--ra2-callback-base',type=Path,help='retain earlier menu choices after adding callback blocks')
    p.add_argument('--yuri-base',type=Path,help='earlier openings with retained Yuri blocks')
    p.add_argument('--mo-dirs', nargs=2, type=Path, metavar=('BASE','PATCH'),
                   help='inspect local 3.3.0 and 3.3.6 directories for a non-playable status card')
    p.add_argument('--menu-clip',type=Path,help='private silent Yuri menu loop from menu_clip.py')
    p.add_argument('--previews',type=Path,help='local numbered map previews')
    p.add_argument('--sov01-module',type=Path,help='tested RA2 army build with matching adjacent meta.json')
    args = p.parse_args()
    rows = [json.loads(line) for path in args.evidence for line in path.read_text().splitlines() if line.strip()]
    stage(args.packages,args.dest,args.release,args.video,rows,args.traces,args.ra2_callback_base,args.yuri_base,args.mo_dirs,args.menu_clip,args.previews,args.sov01_module)
