"""Pair expanded private translations with their matching initialization data."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from source_site import digest, layout, refresh_offline, reindex, relative, write


def stage(base, expanded, wasm, out, omega=None):
    if out.exists() or out.resolve().is_relative_to(base.resolve()):
        raise ValueError('Use a new directory outside the base site')
    layout(base)
    versions = json.loads((base/'versions.json').read_bytes())
    if bool(versions.get('mental-omega',{}).get('omega')) != bool(omega):
        raise ValueError('An active MO site needs matching linked MO inputs')
    out.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=out.parent) as tmp:
        site = Path(tmp)/'site'
        shutil.copytree(base,site)
        for game in ('ra2','yuri'):
            config = json.loads((site/relative(versions[game]['config'])).read_bytes())
            code = (site/relative(config['wasm'])).parent
            checks = json.loads((code/'checksums.json').read_bytes())
            updated = False
            for sub, folder, name in [('main', '', game), ('launcher', 'launcher', game+'-launcher')]:
                source = expanded/game/sub
                dest = code/folder
                profile = json.loads((source/'coverage.json').read_bytes())['profile']
                if json.loads((dest/'meta.json').read_bytes())['sha256'] != profile:
                    raise ValueError(f'Wrong profile for {name}')
                for src, target in [(source/'pe.bin', dest/'pe.bin'),
                                    (wasm/(name+'.wasm'), dest/('debug.wasm' if folder else game+'.wasm'))]:
                    key = target.relative_to(code).as_posix()
                    updated |= digest(src) != checks[key]
                    shutil.copyfile(src,target)
                checks[(dest/'pe.bin').relative_to(code).as_posix()] = digest(dest/'pe.bin')
            if updated:
                write(code/'checksums.json',checks)
                reindex(site,versions,game)
        write(site/'versions.json',versions)
        if omega:
            dest = site/'omega'
            checks = json.loads((dest/'checksums.json').read_bytes())
            for key in ('debug.wasm','meta.json','data.bin','license_ares.txt'):
                src = wasm/'omega.wasm' if key=='debug.wasm' else omega/key
                shutil.copyfile(src,dest/key)
                checks[key] = digest(dest/key)
            write(dest/'checksums.json',checks)
        refresh_offline(site)
        site.rename(out)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('base','expanded','wasm','output'):
        cli.add_argument(name,type=Path)
    cli.add_argument('--omega',type=Path)
    args = cli.parse_args()
    stage(args.base,args.expanded,args.wasm,args.output,args.omega)
