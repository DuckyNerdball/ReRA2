"""Decode consecutive full RA2 groups within the current slice, preserving guest exits."""
import argparse
from hashlib import sha256
from pathlib import Path
import sys

DIGEST='23db1de8d94dce9375e081ba2ab8162b58bb775cf797375cf56cb39b0da466f0'


def install(h):
    original=h.specialize
    def specialize(src,parts,main,headers,work,hot,**kwargs):
        text=(src/'blocks_00401000.cpp').read_text()
        digest=sha256()
        for pc in h.AUDIO_GROUP_PCS:
            start=text.index(f'void fn_{pc:08x}(')
            digest.update(text[start:text.index('\n}',start)+2].encode())
        if digest.hexdigest()!=DIGEST or not kwargs['audio']:
            raise ValueError('changed group translations')
        original(src,parts,main,headers,work,hot.union(h.AUDIO_GROUP_PCS),**kwargs)
        file=work/'main.cpp'
        code=h.replace_once(file.read_text(),'#define cpu',h.AUDIO_GROUPS+'\n#define cpu')
        for pc,stereo in [(0x40aa81,'false'),(0x40ab15,'true')]:
            marker=f'case {pc}: L{pc}:'
            code=h.replace_once(code,marker,marker+f'''
            {{int n=audio_groups<{stereo}>(&cpu,previous,8192-i);if(n){{i+=n-1;continue;}}}}''')
        file.write_text(code)
    h.specialize=specialize


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('-j',type=int,default=8)
    args=parser.parse_args()
    sys.path.insert(0,str(args.kit.resolve()/'tools'))
    import hot_blocks
    import source_build
    install(hot_blocks)
    source_build.build(args.output.resolve(),['ra2'],args.j,development=True)
