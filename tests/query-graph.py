"""Join profiled infantry calls by guest return context in a disposable build."""
import argparse
import json
from collections import Counter
from pathlib import Path
import re
import sys


def samples(path,first=0,last=2**31):
    counts=Counter()
    for line in path.read_text().splitlines():
        if line.startswith('ROUTE '):
            _,step,n,seq=line.split()
            if not first<=int(step)<=last:
                continue
            pcs=tuple(int(pc,16) for pc in seq.split(','))
            if pcs[:2]==(0x427814,0x503190):
                counts[pcs[1:]]+=int(n)
    if not counts:
        raise ValueError('missing infantry samples')
    return counts


def coverage(kit,log):
    src=kit/'src/ra2/main'
    all_paths=samples(log)
    for train,test in [(all_paths,all_paths),(samples(log,last=55),samples(log,first=56))]:
        paths=[path for path,n in train.most_common(20)]
        actions={}
        required=set().union(*paths)
        for name,pcs in json.loads((src/'manifest.json').read_text()).items():
            selected=required.intersection(pcs)
            if selected:
                text=(src/name).read_text()
                for pc in selected:
                    start=text.index(f'void fn_{pc:08x}(')
                    body=text[start:text.index('\n}',start)]
                    actions[pc]=re.findall(r'/\* [0-9a-f]{8} (\w+)',body)[-1]
        edges=graph(paths,actions)
        covered=total=full=0
        for path,count in test.items():
            total+=count*len(path)
            node=(),0x503190
            for i,pc in enumerate(path):
                if i:
                    node=edges[node].get(pc)
                if node is None:
                    break
                covered+=count
            else:
                full+=count
        print('all' if train is test else 'steps 56-110',
              full,'/',sum(test.values()),'complete,',covered,'/',total,'blocks')



def graph(paths,actions):
    edges={}
    for path in paths:
        stack=()
        for i,pc in enumerate(path):
            targets=edges.setdefault((stack,pc),{})
            if actions[pc]=='CALL':
                stack+=pc,
            elif actions[pc]=='RET':
                if not stack:
                    if i!=len(path)-1:
                        raise ValueError('early return')
                    break
                stack=stack[:-1]
            if i+1<len(path):
                nxt=path[i+1]
                targets[nxt]=(stack,nxt)
    return edges


def emit(edges):
    # A depth-first backedge is the only place where a fresh budget
    # reservation is needed. Ignore those edges when bounding a segment.
    lengths={}
    back=set()
    def visit(node):
        lengths[node]=0
        longest=0
        for nxt in edges[node].values():
            if nxt not in lengths:
                visit(nxt)
            if lengths[nxt]==0:
                back.add((node,nxt))
            else:
                longest=max(longest,lengths[nxt])
        lengths[node]=longest+1
    head=(),0x503190
    visit(head)
    labels={node:'B'+str(i) for i,node in enumerate(edges)}
    out=['static __attribute__((noinline)) int query_graph(X86 *state,uint32_t &last,int budget){',
         'X86 &local=*state; int n=0;',f'goto {labels[head]};']
    for node,targets in edges.items():
        pc=node[1]
        out.append(f'{labels[node]}: hot_{pc:08x}(&local); ++n;')
        for target,nxt in targets.items():
            check=f' && n+{lengths[nxt]}<=budget' if (node,nxt) in back else ''
            out.append(f'if(local.eip=={target}{check})goto {labels[nxt]};')
        out.append(f'last={pc}; goto done;')
    out.append('done: return n;}')
    return '\n'.join(out),lengths[head]


def install(h,paths):
    army=h.army_blocks
    required=set().union(*paths)
    h.army_blocks=lambda parts:army(parts)|required
    original=h.specialize
    def specialize(src,parts,main,kit,work,*args,**kwargs):
        original(src,parts,main,kit,work,*args,**kwargs)
        file=work/'main.cpp'
        text=file.read_text()
        actions={}
        for pc in required:
            start=text.index(f'void hot_{pc:08x}(')
            body=text[start:text.index('\n}',start)]
            actions[pc]=re.findall(r'/\* [0-9a-f]{8} (\w+)',body)[-1]
        edges=graph(paths,actions)
        code,reserve=emit(edges)
        print(len(edges),'nodes,',reserve,'block reservation',flush=True)
        text=h.replace_once(text,'#define cpu',code+'\n#define cpu')
        pc=0x503190
        label=f'case {pc}: L{pc}:'
        text=h.replace_once(text,label,label+f'''
if(i<=8192-{reserve}){{i+=query_graph(&cpu,previous,8192-i)-1;continue;}}''')
        file.write_text(text)
    h.specialize=specialize


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('log',type=Path)
    parser.add_argument('-j',type=int,default=8)
    parser.add_argument('--coverage',action='store_true')
    args=parser.parse_args()
    if args.coverage:
        coverage(args.kit,args.log)
        sys.exit()
    sys.path.insert(0,str(args.kit.resolve()/'tools'))
    import hot_blocks
    import source_build
    install(hot_blocks,[path for path,n in samples(args.log).most_common(20)])
    source_build.build(args.output.resolve(),['ra2'],args.j,development=True)
