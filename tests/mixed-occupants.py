"""Exercise mixed stationary, moving and self occupants in an isolated RA2 build."""
import argparse
from pathlib import Path
import sys
from hashlib import sha256


def install(h,kit):
    import json
    src=kit/'src/ra2/main'
    parts=json.loads((src/'manifest.json').read_text())
    owner,=[name for name,pcs in parts.items() if 0x5038c7 in pcs]
    text=(src/owner).read_text()
    start=text.index('void fn_005038c7(')
    body=text[start:text.index('\n}',start)+2]
    if sha256(body.encode()).hexdigest()!='c93a32c5221b98fa62409583990d70f57ad494552219049cf5aa5cd4fcfc98fa':
        raise ValueError('unexpected stationary occupant translation')
    original=h.register_trace

    def emit(trace,occupants=False):
        function,case=original(trace,occupants)
        if occupants:
            # The existing 59-block reservation covers either terminal block.
            # Self takes only the initial comparison and the link advance.
            function=h.replace_once(function,'if(local.eip!=%d) goto done;'%0x50345b,
                'if(local.eip==0x5038cb) goto advance_link;\nif(local.eip!=0x50345b) goto done;')
            function=h.replace_once(function,'if(local.eip!=%d) goto done;'%0x5038cb,
                """if(local.eip==0x5038c7){
                    hot_005038c7(&local); last=0x5038c7; ++count;
                    goto after_link;
                }
                advance_link: if(local.eip!=0x5038cb) goto done;""")
            function=h.replace_once(function,'if(local.eip!=%d) break;'%0x5038d2,
                'after_link: if(local.eip!=0x5038d2) break;')
        return function,case

    h.register_trace=emit


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    kit=args.kit.resolve()
    sys.path.insert(0,str(kit/'tools'))
    import hot_blocks
    import source_build
    install(hot_blocks,kit)
    source_build.build(args.output.resolve(),['ra2'],8,development=True)
