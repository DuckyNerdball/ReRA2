"""Prepare private browser clips from the local RA2 movie archive."""
import json
from pathlib import Path
import subprocess
import sys
import shutil
from tempfile import TemporaryDirectory

from stage import ROOT, blob, write, refresh_offline


def prepare(mount, root, optimized=None):
    index = json.loads((root/'versions.json').read_bytes())['ra2']
    path = root/index['config']
    config = json.loads(path.read_bytes())
    name = 'movies01.mix'
    spec = json.loads((ROOT/'private/ra2.json').read_bytes())['files'][name]
    digest, size = spec['sha256'], spec['bytes']
    with TemporaryDirectory(dir=root.parent) as tmp, open(mount['image'],'rb') as src:
        with (Path(tmp)/name).open('w+b') as archive:
            for start,end in mount['entries'][name]:
                src.seek(start)
                archive.write(src.read(end-start))
            if archive.tell()!=size:
                raise ValueError('unexpected movie archive size')
            obj = blob(archive,[(0,size)],size,digest,root)
            clips = {}
            # BinkOpen positions observed in ALL01T, including the radar transmission.
            for offset in (620,60855564,92385212):
                archive.seek(offset)
                header = archive.read(44)
                if header[:3]!=b'BIK':
                    raise ValueError('unexpected clip header')
                length = int.from_bytes(header[4:8],'little')+8
                dest = 'all01t-'+str(offset)+'.bin'
                archive.seek(offset)
                subprocess.run(['ffmpeg','-loglevel','error','-i','pipe:0','-c:v','libx264',
                    '-preset','veryfast','-crf','17','-pix_fmt','yuv420p','-c:a','aac',
                    '-movflags','+faststart','-f','mp4',str(Path(tmp)/dest)],
                    input=archive.read(length),check=True)
                (Path(tmp)/dest).replace(root/dest)
                clips[str(offset)]='./'+dest
    config['briefingMedia'] = dict(mission='all01t.map',clips=clips,size=size,
        archive=dict(blockSize=config['menu']['blockSize'],objects={digest:obj},
                     mounts=[dict(path=name,size=size,digest=digest)]))
    if optimized:
        dest = Path(config['wasm']).with_name('campaign.wasm')
        shutil.copyfile(optimized,root/dest)
        config.setdefault('campaignModules',{})['all01t.map']='./'+str(dest)
    write(path,config)
    refresh_offline(root)


if __name__=='__main__':
    prepare(json.loads(Path(sys.argv[1]).read_bytes()),Path(sys.argv[2]),*sys.argv[3:])
