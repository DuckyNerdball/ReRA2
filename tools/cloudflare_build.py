"""Prepare a private, movie-free site and R2 inventory locally. Never upload."""
import argparse
import csv
import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory

from site_index import refresh_offline, write
from source_site import digest, layout, relative

ROOT = Path(__file__).resolve().parents[1]


def allowed_mounts():
    with (ROOT/'docs/plan/assets.csv').open() as f:
        rows = list(csv.DictReader(f))
    movies = {r['sha256'] for r in rows if r['candidate_group'] == 'video'}
    return {(r['source'], r['file'], int(r['bytes']), r['sha256']) for r in rows
            if r['candidate_group'] != 'build-review' and r['sha256'] not in movies}


def objects_for(game, menu, allowed):
    keys = set()
    for m in menu['mounts']:
        item = m['path'], m['size'], m['digest']
        if not any((source, *item) in allowed for source in (game, 'shared')):
            raise ValueError(f"unexpected Cloudflare mount: {game}/{m['path']}")
        keys.add(m['digest'])
    if keys != menu['objects'].keys():
        raise ValueError('unmounted cloud object')
    return {Path('objects/sha256')/key[:2]/key for key in keys}


def prepare(source, output):
    if output.exists() or output.resolve().is_relative_to(source.resolve()):
        raise ValueError('choose a new directory outside the source site')
    files, modules = layout(source)
    versions = json.loads((source/'versions.json').read_bytes())
    allowed = allowed_mounts()
    objects = set()
    binaries = set()
    profiles = {}
    for game in ('ra2','yuri'):
        entry = versions[game]
        if 'optional' in entry or 'required' in entry:
            raise ValueError('use a staged site, not a download installation')
        path = relative(entry['config'])
        profile = json.loads((source/path).read_bytes())
        profile.pop('briefingMedia', None)
        profiles[path] = profile
        objects.update(objects_for(game, profile['menu'], allowed))
        code = modules[game].parent
        binaries.update(code/name for name in ('pe.bin','launcher/pe.bin','server.bin'))
        if 'menuClip' in profile:
            if game != 'yuri' or relative(profile['menuClip']) != Path('menu-yuri.bin'):
                raise ValueError('unrecognized menu animation')
            binaries.add(Path('menu-yuri.bin'))

    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        export = Path(tmp)/'release'
        site = export/'site'
        for path, checksum in files.items():
            # Copy only mounted game objects and known host binaries. This
            # also excludes the old all01t-*.bin files and unlisted extras.
            if path.parts[0] == 'objects' and path not in objects:
                continue
            if path.parts[0] == 'campaign-media' or path.suffix == '.bin' and path not in binaries:
                continue
            dest = site/path
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source/path, dest)
            if digest(dest) != checksum:
                raise ValueError(f'changed input: {path}')
        for path, profile in profiles.items():
            write(site/path, profile)
            write((site/path).with_name('mounts.json'), profile['menu'])
        # The local-only expansion is absent from the cloud inventory.
        if versions.get('mental-omega', {}).pop('omega', None):
            write(site/'versions.json', versions)
        refresh_offline(site)
        subprocess.run(['node', ROOT/'tools/audit-stage.mjs', site, '--offline', '--all-choices',
                        '--inventory', export/'inventory.json'], check=True)
        manifest = json.loads((export/'inventory.json').read_bytes())
        if {Path(e['key']) for e in manifest['entries']} != objects:
            raise ValueError('R2 inventory does not match non-video mounts')
        worker = export/'worker'
        worker.mkdir()
        sizes = {e['key']: e['size'] for e in manifest['entries']}
        (worker/'sizes.mjs').write_text('export default '+json.dumps(sizes)+'\n')
        shutil.copyfile(ROOT/'worker/objects.mjs', worker/'objects.mjs')
        export.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    prepare(args.source, args.output)
