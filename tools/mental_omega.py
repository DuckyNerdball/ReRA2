"""Read-only 3.3.6 patch inventory. No launch, installation or network access."""
import argparse
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
YURI = ('gamemd.exe', 'binkw32.dll', 'blowfish.dll', 'language.mix', 'langmd.mix', 'ra2.mix', 'ra2md.mix')
EXTENSIONS = ('ares.dll', 'ares.dll.inj', 'syringe.exe')
MUSIC = {'thememo.mix', 'theme.mix', 'thememd.mix', 'expandmo94.mix', 'expandmo10.mix',
         'expandmo11.mix', 'chaoticimpulse.xnb', 'mainmenu.xnb'}
# Known UI sound effects in this patch. Other audio is never opened.
EFFECTS = {'resources/'+name+'.wav' for name in (
    'button', 'checkbox', 'dropdown', 'gamecreated', 'joingame', 'leavegame',
    'message', 'pm', 'return', 'mainmenu/button')}


def yuri_records(root):
    inventory = json.loads((root/'private/yuri.json').read_text())
    profile = json.loads((root/'profiles/yuri.json').read_text())
    with (root/'docs/plan/assets.csv').open() as stream:
        reference = {r['file']: r for r in csv.DictReader(stream)
                     if r['source'] in ('shared', 'yuri') and r['file'] in YURI}
    checks = {}
    for name in YURI:
        record = inventory['files'].get(name)
        expected = reference.get(name)
        if not record or not expected:
            checks[name] = 'missing_record'
        elif (record.get('bytes') != int(expected['bytes']) or
              record.get('sha256') != expected['sha256'] or
              not re.fullmatch('[a-f0-9]{64}', expected['sha256'])):
            checks[name] = 'mismatch'
        else:
            checks[name] = 'match'
    meta = inventory['meta']
    exe = 'gamemd.exe'
    profile_ok = (profile.get('game') == 'yuri' and profile.get('executable') == exe and
                  profile.get('menu_version') == '1.001' and
                  profile.get('pe_version') == meta.get('pe_versions', {}).get(exe) == '1.0.1.1' and
                  profile.get('sha256') == meta.get('programs', {}).get(exe) ==
                  inventory['files'].get(exe, {}).get('sha256') and checks[exe] == 'match')
    matched = profile_ok and all(v == 'match' for v in checks.values())
    return dict(status='records_match' if matched else 'blocked', files=checks,
                profile_match=profile_ok, release=profile.get('release'),
                scope='Inventory metadata only. Patch provenance not established.')


def key(path):
    path = path.replace('\\', '/')
    if ':' in path or any(not part or part in ('.', '..') or part.rstrip('. ') != part
                          for part in path.split('/')):
        raise ValueError('Unsafe path: '+path)
    return path.casefold()


def index(folder):
    if not folder.is_dir():
        raise ValueError('Expected an extracted directory')
    files = {}
    for path in folder.rglob('*'):
        if path.is_symlink():
            raise ValueError('Symlink in input: '+path.name)
        if not path.is_file():
            continue
        name = key(path.relative_to(folder).as_posix())
        if name in files:
            raise ValueError('Ambiguous path: '+name)
        files[name] = path
    return files


def manifest(file):
    section = version = None
    entries = {}
    duplicates = Counter()
    for line in file.read_text(encoding='utf-8-sig').splitlines():
        line = line.strip()
        if not line or line.startswith(';'):
            continue
        if line.startswith('[') and line.endswith(']'):
            section = line[1:-1]
            continue
        path, sep, value = line.partition('=')
        if section == 'DTA' and path == 'Version':
            if version is not None:
                raise ValueError('Duplicate version')
            version = value
        if section != 'FileVersions':
            continue
        if not sep or not re.fullmatch('[0-9]{16,48},[0-9]+', value):
            raise ValueError('Invalid FileVersions entry: '+path)
        name = key(path)
        checksum, size = value.split(',')
        record = dict(path=path.replace('\\', '/'), decimal_md5=checksum, kib=int(size))
        if name in entries:
            if entries[name] != record:
                raise ValueError('Conflicting duplicate: '+path)
            duplicates[name] += 1
        entries[name] = record
    if not entries or not version:
        raise ValueError('Missing version or FileVersions')
    return version, entries, dict(duplicates)


def excluded(name):
    path = Path(name)
    return (path.name in MUSIC or 'music' in name or
            (path.suffix in {'.wav', '.wma', '.mp3', '.ogg', '.flac', '.aac', '.mid', '.m4a', '.aud'}
             and name not in EFFECTS))


def inspect_file(name, expected, patch, base):
    source = 'patch' if name in patch else 'base' if name in base else None
    row = dict(expected, source=source, excluded_audio=excluded(name))
    if not source:
        return dict(row, status='missing')
    file = (patch if source == 'patch' else base)[name]
    size = file.stat().st_size
    row.update(bytes=size, size_match=size//1024 == expected['kib'])
    if row['excluded_audio']:
        return dict(row, status='unchecked_audio' if row['size_match'] else 'size_mismatch')
    # Confirmed with readmeMO.txt, BattleClient.ini and MentalOmegaMaps.ini:
    # unsigned decimal bytes without padding or separators, truncated KiB.
    # Legacy inventory comparison only. It is not an authenticity check.
    md5 = hashlib.md5(usedforsecurity=False)
    sha = hashlib.sha256()
    with file.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024*1024), b''):
            md5.update(chunk)
            sha.update(chunk)
    actual = ''.join(str(b) for b in md5.digest())
    matched = actual == expected['decimal_md5']
    return dict(row, checksum_match=matched, sha256=sha.hexdigest(),
                status='match' if matched and row['size_match'] else 'mismatch')


def audit(patch, base=None, root=ROOT):
    first = index(patch)
    if 'version' not in first:
        raise ValueError('Missing patch version')
    version, entries, duplicates = manifest(first['version'])
    if version != '3.3.6':
        raise ValueError('Expected patch 3.3.6')
    fallback = index(base) if base else {}
    base_version = None
    base_rows = {}
    unlisted = {k: fallback[k].stat().st_size for k in ('expandmo95.mix', 'expandmo96.mix')
                if k in fallback and k not in entries}
    if 'version' in fallback:
        label, originals, _ = manifest(fallback['version'])
        base_version = label.removeprefix('MO ')
        if base_version != '3.3.0':
            raise ValueError('Expected base 3.3.0')
        base_rows = {k: inspect_file(k, v, {}, fallback) for k, v in originals.items()}
        for name in originals:
            unlisted.pop(name, None)
    rows = {k: inspect_file(k, v, first, fallback) for k, v in entries.items()}
    counts = Counter(r['status'] for r in rows.values())
    missing = [k for k, r in rows.items() if r['status'] == 'missing']
    mismatches = [k for k, r in rows.items() if r['status'].endswith('mismatch')]
    extension = {k: rows.get(k, {}).get('status', 'not_listed') for k in EXTENSIONS}
    base_issues = {k: k in first and k in rows and rows[k]['status'] == 'match'
                   for k, r in base_rows.items() if r['status'] not in ('match', 'unchecked_audio')}
    summary = dict(base_issues_replaced_by_patch=base_issues,
                   version=version, base_supplied=base is not None, base_version=base_version,
                   base_counts=dict(Counter(r['status'] for r in base_rows.values())),
                   unlisted_base_mix_bytes=unlisted,
                   manifest_lines=len(rows)+sum(duplicates.values()), unique_paths=len(rows),
                   duplicates=duplicates, counts=dict(counts),
                   sources=dict(Counter(r['source'] for r in rows.values() if r['source'])),
                   excluded_audio=sum(r['excluded_audio'] for r in rows.values()),
                   yuri=yuri_records(root),
                   resources=dict(status='incomplete' if missing or mismatches or not base_version or
                                  not all(base_issues.values())
                                  else 'listed_non_audio_checked',
                                  scope='Patch list only. Not proof of a complete 3.3.0 installation.',
                                  missing=len(missing), mismatches=len(mismatches)),
                   extensions=dict(status='blocked', files=extension,
                                   reason='No verified portable Ares implementation or runtime tests.'),
                   runnable=False)
    return dict(summary=summary, missing=missing, mismatches=mismatches, files=rows, base_files=base_rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--patch', type=Path, default=Path.home()/'Downloads/MentalOmega336Patch')
    parser.add_argument('--base', type=Path, help='Optional extracted 3.3.0 directory')
    parser.add_argument('--output', type=Path, help='New local JSON file outside Downloads and inputs')
    args = parser.parse_args()
    try:
        report = audit(args.patch, args.base)
        if args.output:
            dest = args.output.resolve()
            if any(dest.is_relative_to(p.resolve()) for p in
                   (Path.home()/'Downloads', args.patch, args.base) if p):
                raise ValueError('Output must be outside Downloads and inputs')
            with args.output.open('x', encoding='utf-8') as stream:
                json.dump(report, stream, ensure_ascii=False, indent=2)
                stream.write('\n')
        print(json.dumps(report['summary'], indent=2))
    except (OSError, ValueError, KeyError) as e:
        parser.error(str(e))


if __name__ == '__main__':
    main()
