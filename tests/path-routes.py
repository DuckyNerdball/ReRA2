"""Sample full passability call paths, using the normal cold dispatcher while recording."""
import argparse
from collections import Counter
import json
import sys
from pathlib import Path
from tempfile import TemporaryDirectory


def build(kit, output, jobs):
    sys.path.insert(0,str(kit/'tools'))
    import aot
    import hot_blocks
    specialize = hot_blocks.specialize
    replace = hot_blocks.replace_once

    def sample(src, parts, main, headers, work, *args, **kwargs):
        specialize(src, parts, main, headers, work, *args, **kwargs)
        file = work/'main.cpp'
        text = replace(file.read_text(), 'uint32_t run(uint32_t millis) {', '''
static uint32_t routes[4096][257], used, pendingLength, pathSeed=1;
static bool recording;
uint32_t pathRoutes() { return (uint32_t)(uintptr_t)routes; }
uint32_t takeRoutes() { auto n=used; used=0; return n; }
uint32_t run(uint32_t millis) {
    // Ignore incomplete samples at the time slice boundary. Never change i.
    recording=false;''')
        # Hot edges can enter the case label directly. Keep the test there.
        pc = 0x427814
        label = f'case {pc}: L{pc}:'
        text = replace(text, label, label+'''
            pathSeed=pathSeed*1664525u+1013904223u;
            if((pathSeed>>21)==0 && used<4096) {
                recording=true; pendingLength=0;
                pc=cpu.eip;
                goto tracePath;
            }''')
        text = replace(text, '        switch(pc){', '''        if(recording)goto tracePath;
        switch(pc){''')
        text = replace(text,'        struct Block {','''        tracePath:
        if(recording){
            if(pc==0x427837u) {
                routes[used++][0]=pendingLength;
                recording=false;
            } else if(pendingLength==256)recording=false;
            else routes[used][++pendingLength]=pc;
        }
        struct Block {''')
        file.write_text(text)
    output.mkdir(parents=True,exist_ok=False)
    with TemporaryDirectory(dir=output) as tmp:
        dest=Path(tmp)
        (dest/'meta.json').write_text(json.dumps(dict(game='ra2',launcher=False)))
        exports=aot.EXPORTS
        aot.EXPORTS=[*exports,'pathRoutes','takeRoutes']
        hot_blocks.specialize=sample
        try:
            aot.compile_guest(kit/'src/ra2/main',dest,jobs,2,fast_army=True,peer=True,
                              simd_display=True,core=kit/'core')
        finally:
            hot_blocks.specialize=specialize
            aot.EXPORTS=exports
        (dest/'debug.wasm').replace(output/'ra2.wasm')


def summarize(log):
    counts = Counter()
    with log.open() as source:
        for line in source:
            if line.startswith('ROUTE '):
                _, step, count, pcs = line.split()
                path = tuple(int(pc, 16) for pc in pcs.split(','))
                if not 1 <= len(path) <= 256 or path[0] != 0x427814 or int(count) <= 0:
                    raise ValueError(f'invalid route at step {step}')
                counts[path] += int(count)
    if not counts:
        raise ValueError('no completed samples')
    print(sum(counts.values()), 'completed samples,', len(counts), 'distinct paths')
    for path, count in counts.most_common(5):
        print(count, len(path), ','.join(f'{pc:x}' for pc in path))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    compile_parser = commands.add_parser('build')
    compile_parser.add_argument('kit', type=Path)
    compile_parser.add_argument('output', type=Path)
    compile_parser.add_argument('-j', type=int, default=6)
    commands.add_parser('summary').add_argument('log', type=Path)
    args = parser.parse_args()
    if args.command == 'build':
        build(args.kit.resolve(), args.output.resolve(), args.j)
    else:
        summarize(args.log)
