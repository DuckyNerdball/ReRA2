"""Promote a private development tree after complete matching cold opening runs."""
import argparse
import json
from pathlib import Path
import subprocess

from scenarios import manifests
from site_index import refresh_offline, write
from source_site import digest, relative
from stage import verified_missions

AUDIT = Path(__file__).resolve().with_name('audit-stage.mjs')


def verify(site, evidence, traces):
    # Check the original module pins, assets and complete selectable catalog
    # before using these choices as the required set for the new build.
    subprocess.run(['node', AUDIT, site, '--offline', '--all-choices'], check=True)
    versions = json.loads((site/'versions.json').read_bytes())
    pending = {}
    for game in ('ra2', 'yuri'):
        entry = versions[game]
        folder = (site/relative(entry['config'])).parent
        config = json.loads((folder/'config.json').read_bytes())
        wasm = digest(site/relative(config['wasm']))
        menu = config['menu']
        choices = entry['campaign'] + entry.get('previousOpenings', {}).get('missions', [])
        passed = verified_missions(game, wasm, evidence, {m['path'] for m in menu['mounts']})
        if sorted(choices) != passed:
            raise ValueError(f'{game} opening mismatch: {sorted(set(choices) ^ set(passed))}')
        # Validate all cold traces before writing either profile.
        hints = manifests(traces, menu, game, wasm, choices)
        for path, data in hints.items():
            if path == 'common.json' or path.startswith('campaign/'):
                pending[folder/path] = data
        entry.update(campaign=choices, workingSet=wasm)
        entry.pop('development', None)
        entry.pop('previousOpenings', None)
    for path, data in pending.items():
        write(path, data)
    write(site/'versions.json', versions)
    refresh_offline(site)
    subprocess.run(['node', AUDIT, site, '--offline', '--all-openings'], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('stage', type=Path, help='disposable staging tree updated in place')
    parser.add_argument('traces', type=Path, help='TRACE_DIR from tests/campaign-batch.mjs')
    parser.add_argument('logs', type=Path, nargs='+', help='campaign-batch JSON lines')
    args = parser.parse_args()
    verify(args.stage, [json.loads(line) for log in args.logs for line in log.read_text().splitlines()],
           args.traces)
