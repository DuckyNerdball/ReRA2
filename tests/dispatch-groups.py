"""Split the generated RA2 switch at closed sets of direct transfers for profiling."""
import argparse
import re
import sys
from pathlib import Path


def components(cases, separate):
    edges = {pc: set(map(int,re.findall(r'goto L(\d+);',body))) for pc,body in cases.items()}
    if separate:
        # Classify each entry by reachability from the search and removal
        # loops. Small shared callees can have incoming edges from both.
        owner = dict.fromkeys(edges,0)
        for bit,seed in enumerate((0x427814,0x6ecc17),1):
            todo = [seed]
            while todo:
                pc = todo.pop()
                if not owner[pc] & bit:
                    owner[pc] |= bit
                    todo.extend(edges[pc])
        edges = {pc:{t for t in targets if owner[t]==owner[pc]} for pc,targets in edges.items()}
    for pc, targets in edges.items():
        for target in list(targets):
            edges[target].add(pc)
    seen = set()
    for pc in sorted(edges):
        if pc in seen:
            continue
        group = set()
        todo = [pc]
        while todo:
            key = todo.pop()
            if key not in group:
                group.add(key)
                todo.extend(edges[key]-group)
        seen.update(group)
        yield (owner[pc] if separate else 0), sorted(group)


def split(text, separate=False):
    prefix, switch = text.split('        switch(pc){\n')
    body, rest = switch.split('\n        }\n        struct Block {')
    cases = {}
    for part in re.split(r'(?=^case \d+: L\d+:)', body, flags=re.M):
        if not part:
            continue
        label, code = part.split(':',1)
        pc = int(label.split()[1])
        if pc in cases or not code.startswith(f' L{pc}:') or not 0x400000 <= pc < 0x800000:
            raise ValueError(label)
        cases[pc] = code
    groups = []
    last = None
    for owner,group in components(cases,separate):
        if last!=owner or len(group)+len(groups[-1])>48:
            last = owner
            groups.append([])
        groups[-1].extend(group)
    print('groups',[(hex(g[0]),len(g)) for g in groups],flush=True)
    if not groups or len(groups)>63 or max(map(len,groups))>1024:
        raise ValueError('invalid dispatch group size')
    functions = []
    init = ['static uint16_t routes[0x400000];','static bool ready;','if(!ready){']
    dispatch = ['if (pc-0x400000u<0x400000u) {',
                'const unsigned route=routes[pc-0x400000u];','switch(route>>10){']
    for index,group in enumerate(groups,1):
        name = f'group_{group[0]:08x}'
        functions.append(f'static __attribute__((noinline)) int {name}(unsigned slot, int i) {{')
        # Preserve the original meaning of continue, including nested pixel loops.
        functions.append('do { switch(slot) {')
        external = set()
        for slot,pc in enumerate(group):
            external.update(map(int,re.findall(r'goto L(\d+);',cases[pc])))
            init.append(f'routes[{pc-0x400000}]={index*1024+slot};')
            functions.append(f'case {slot}:'+cases[pc])
        # The caller increments i before a direct goto. When the target
        # lives elsewhere, let run's own loop increment i in its place.
        for target in sorted(external-set(group)):
            functions.append(f'L{target}: return i-1;')
        functions.append('default: __builtin_trap(); } } while(false); return i; }')
        dispatch.append(f'case {index}: i={name}(route&1023,i); continue;')
    init.append('ready=true;}')
    dispatch.append('}}')
    marker = 'uint32_t run(uint32_t millis) {'
    head, loop = prefix.split(marker)
    return '\n'.join([head,*functions,marker,*init,loop,*dispatch,'        struct Block {'+rest])


def build(kit, output, jobs, separate):
    sys.path.insert(0,str(kit/'tools'))
    import hot_blocks
    import source_build
    original = hot_blocks.specialize

    def grouped(*args, **kwargs):
        original(*args, **kwargs)
        file = args[4]/'main.cpp'
        file.write_text(split(file.read_text(),separate))

    hot_blocks.specialize = grouped
    try:
        source_build.build(output,['ra2'],jobs,development=True,path_queries=True,
                           audio=True,profile_names=True,limit_inlining=True)
        (output/'meta.json').write_text('{"game":"ra2"}\n')
    finally:
        hot_blocks.specialize = original


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('-j',type=int,default=6)
    parser.add_argument('--separate',action='store_true',help='separate search and removal paths')
    args = parser.parse_args()
    build(args.kit.resolve(),args.output.resolve(),args.j,args.separate)
