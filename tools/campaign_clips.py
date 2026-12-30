"""Convert local campaign archives for browser playback at native BinkOpen offsets."""
import json
import re
from hashlib import sha256
from pathlib import Path
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory

from stage import ROOT, blob, write, refresh_offline

ARCHIVES = {'ra2': ('movies01.mix', 'movies02.mix'), 'yuri': ('movmd03.mix',)}


def movies(data):
    # MIX files contain other resources too. Match the complete Bink header
    # and skip encoded payloads so embedded byte sequences cannot become clips.
    end = 0
    for match in re.finditer(rb'BIK[bfghik]', data):
        start = match.start()
        if start < end or start + 44 > len(data):
            continue
        size, frames, largest, _, w, h, rate, divisor = struct.unpack_from('<8I', data, start+4)
        if (w,h) not in ((140,110),(640,480),(800,600)):
            continue
        end = start + size + 8
        if not frames or not rate or not divisor or not largest or largest > size or end > len(data):
            raise ValueError(f'invalid local Bink header at {start}')
        yield start, memoryview(data)[start:end]


def is_radar(movie):
    return struct.unpack_from('<II', movie, 20) == (140, 110)


def convert(movie, root, tmp):
    dest = Path('campaign-media') / (sha256(movie).hexdigest()+'.bin')
    if not (root/dest).exists():
        (root/dest).parent.mkdir(exist_ok=True)
        source = tmp/'input.bik'
        source.write_bytes(movie)
        output = tmp/'converted.mp4'
        subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-i',source,'-c:v','libx264',
                        '-threads','5','-preset','veryfast','-crf','17','-pix_fmt','yuv420p',
                        '-c:a','aac','-movflags','+faststart',output],check=True)
        output.replace(root/dest)
    return './'+dest.as_posix()


def prepare(mount, root):
    game = mount['game']
    index = json.loads((root/'versions.json').read_bytes())[game]
    path = root/index['config']
    config = json.loads(path.read_bytes())
    specs = json.loads((ROOT/f'private/{game}.json').read_bytes())['files']
    archive = dict(blockSize=config['menu']['blockSize'],objects={},mounts=[])
    clips = {}
    radar = []
    with TemporaryDirectory(dir=root.parent) as tmp, open(mount['image'],'rb') as src:
        for name in ARCHIVES[game]:
            digest, size = specs[name]['sha256'], specs[name]['bytes']
            with (Path(tmp)/name).open('w+b') as stream:
                for start,end in mount['entries'][name]:
                    src.seek(start)
                    stream.write(src.read(end-start))
                if stream.tell()!=size:
                    raise ValueError('unexpected movie archive size')
                archive['objects'][digest] = blob(stream,[(0,size)],size,digest,root)
                archive['mounts'].append(dict(path=name,size=size,digest=digest))
                stream.seek(0)
                count = 0
                for offset, movie in movies(stream.read()):
                    key = f'{size}:{offset}'
                    if key in clips:
                        raise ValueError(f'ambiguous Bink offset {key}')
                    clips[key] = convert(movie,root,Path(tmp))
                    if is_radar(movie):
                        radar.append(key)
                    count += 1
                if not count:
                    raise ValueError(f'no movies in {name}')
                print(name,count,flush=True)
    config['briefingMedia'] = dict(clips=clips,archive=archive,radar=radar)
    write(path,config)
    refresh_offline(root)


if __name__=='__main__':
    prepare(json.loads(Path(sys.argv[1]).read_bytes()),Path(sys.argv[2]))
