"""Mission labels for private builds, read only from the mounted game files."""
import json
import re


def retail(package, game):
    mount = json.loads((package/'mount.json').read_bytes())
    entries = mount['entries'].get('ra2md.csf' if game == 'yuri' else 'ra2.csf', [])
    if not entries:
        return {}
    with (package/'assets.bin').open('rb') as source:
        data = bytearray()
        for start, end in entries:
            source.seek(start)
            data.extend(source.read(end-start))
    labels = {}
    for m in re.finditer(rb' LBL.{8}(Name|Brief|LoadBrief|LoadMsg):((?:ALL|SOV|TRN)\d\d)(MD)?(?: RTS|WRTS)(.{4})', data, re.I | re.S):
        if bool(m[3]) != (game == 'yuri'):
            continue
        length = int.from_bytes(m[4], 'little')*2
        if length > 16384 or m.end()+length > len(data):
            continue
        value = bytes(255-x for x in data[m.end():m.end()+length]).decode('utf-16le').strip()
        labels.setdefault(m[2].decode().lower(), {})[m[1].decode().lower()] = value
    return labels


def ini(path):
    sections = {}
    for line in path.read_text(encoding='cp1252', errors='replace').splitlines():
        line = line.strip()
        if line.startswith('['):
            section = sections.setdefault(line[1:].split(']')[0].upper(), {})
        elif sections and line and not line.startswith(';') and '=' in line:
            key, value = line.split('=', 1)
            section[key.strip()] = value.strip()
    return sections


def omega(patch):
    sections = ini(patch/'INI/BattleClient.ini')
    results = []
    group = ''
    for entry in sections['BATTLES'].values():
        key = entry.split(';')[0].strip().upper()
        item = sections[key]
        name = item['Description'].strip(' -')
        if 'Scenario' not in item:
            group = name
        else:
            results.append(dict(id=key, group=group, name=name,
                                brief=item.get('LongDescription', '').replace('@', '\n')))
    maps = ini(patch/'INI/MentalOmegaMaps.ini')
    catalog = [dict(name=v['Description'], modes=v['GameModes'].split(','),
                    min=int(v['MinPlayers']), players=v['MaxPlayers'])
               for k, v in maps.items() if k.startswith('MAPSMO') and
               all(field in v for field in ('Description','GameModes','MaxPlayers'))]
    return dict(missions=results, maps=catalog)
