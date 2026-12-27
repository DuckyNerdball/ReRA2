"""Check a standalone C++ dispatch graph without opening guest executables."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re

# Include callback roots that may have no direct incoming edges. These are
# pinned to the two supported profiles, independently of export history.
RENDERERS = {
    "ra2": (0x71a180, 0x71a330, 0x71a4d0, 0x71a710, 0x71a950, 0x71ab40,
            0x71ad30, 0x71afa0, 0x71b220, 0x71b3e0, 0x71b5a0, 0x71b7e0,
            0x798a00, 0x798b00, 0x798c00, 0x798d20, 0x798e40, 0x798f40),
    "yuri": (0x756dd0, 0x756f80, 0x757120, 0x757360, 0x7575a0, 0x757790,
             0x757980, 0x757bf0, 0x757e70, 0x758030, 0x7581f0, 0x758430,
             0x7df7c0, 0x7df8c0, 0x7df9c0, 0x7dfae0, 0x7dfc00, 0x7dfd00),
}

# Array destructors pushed before the call to 0x40afd0 (CALL EBP at 0x40aff5).
YURI_DESTRUCTORS = (0x40d260, 0x50ff40, 0x6f25d0)
# Mission briefing (dialog 268) passes its callback in EDX at 63b196 / 65f62e.
# Save list sorting passes a comparator to qsort at 0x53c345 in RA2.
# The remaining dialog procedures for Delete Game, Game Controls and confirmation
# are passed via EDX, outside the direct call graph.
# Game Controls writes floating-point options through the CRT dispatch table.
# Campaign score dialog 259 loads EDX at 0x69a6ae / 0x6c8ed7.
SIDEBAR_CALLBACKS = {
    'ra2': (0x69a7d0, 0x63b270, 0x53c650, 0x53b650, 0x4cfc00, 0x5b48c0,
            0x787168, 0x786e12, 0x786e78, 0x786db8, 0x786e60, *RENDERERS["ra2"]),
    'yuri': (0x6c8ff0, 0x65f710, 0x559d30, 0x558cb0, 0x4e1fe0, 0x5d36a0,
             0x7ceed8, 0x7ceb82, 0x7cebe8, 0x7ceb28, 0x7cebd0, *RENDERERS["yuri"], *YURI_DESTRUCTORS),
}

# Web skirmish setup, campaign selection and native dispatch continuations
# are reached by setting EIP directly, outside normal translated calls.
LAUNCH_TARGETS = {
    'ra2': (0x5c34d0,0x683302,0x683c47,0x6833aa,0x683cb7,
            0x5138db,0x5138f9,0x513905,0x513bcd,0x513cbb),
    'yuri': (0x5e2f80,0x6ad63b,0x6ae31c,0x6ad703,0x6ae38c,
             0x52dc8c,0x52dcaa,0x52dcb6,0x52df48,0x52e036),
}
REQUIRED = {game: roots + LAUNCH_TARGETS[game] for game,roots in SIDEBAR_CALLBACKS.items()}

# Match the generated statements, not the disassembly comments. Returns
# normally load EIP from the stack and aren't constant control-flow edges.
TOKENS = re.compile(
    rb'void fn_([a-f0-9]{8})\([^)]*\)\s*\{'
    rb'|recomp_(call|jump)\(c,\s*([^;\n]+?)\);'
    rb'|TAIL_FN\(([a-f0-9]+)\)'
    rb'|(recomp_unmodelled|recomp_out|outsd)\(c\b')
CONSTANT = re.compile(rb'0x([a-f0-9]+)u?')
BINDING = re.compile(rb'^\{(\d+),(\d+)\},',re.M)
LAUNCH = re.compile(rb'\{(\d+),\s*fn_([a-f0-9]{8})\}')


def audit(src, details=False):
    parts=json.loads((src/'manifest.json').read_bytes())
    pcs={pc for group in parts.values() for pc in group}
    if not pcs or len(pcs)!=sum(map(len,parts.values())):
        raise ValueError('empty or duplicate dispatch manifest')
    counts=Counter()
    computed=[]
    missing=set()
    omega='extension.cpp' in parts
    for file,expected in parts.items():
        if Path(file).name!=file or not file.endswith('.cpp'):
            raise ValueError(file)
        unit=(src/file).read_bytes()
        if file=='extension.cpp':
            bindings=BINDING.findall(unit)
            if not bindings or f'omegaCount={len(bindings)};'.encode() not in unit:
                raise ValueError('invalid Ares binding table')
            for site,entry in bindings:
                for target in (int(site),int(site)+0x5000000,int(entry)):
                    if target not in pcs:
                        missing.add((int(site),target,'binding'))
            counts['bindings']=len(bindings)
        actual=set()
        pc=None
        for token in TOKENS.finditer(unit):
            if token[1]:
                pc=int(token[1],16)
                if pc in actual:
                    raise ValueError(f'{file}: duplicate definition {pc:#x}')
                actual.add(pc)
                continue
            if pc is None or token[5]:
                raise ValueError(f'{file}: unsupported code in {pc}: {token[0]!r}')
            if token[4]:
                kind='tail'
                target=int(token[4],16)
            else:
                kind=token[2].decode()
                immediate=CONSTANT.fullmatch(token[3])
                if not immediate:
                    counts['computed_'+kind]+=1
                    if details:
                        computed.append((hex(pc),kind,token[3].decode()))
                    continue
                target=int(immediate[1],16)
            counts[kind]+=1
            if target not in pcs:
                # The throw helper's nominal return PC is switch data. Verify
                # both the call site and the table reference in this unit.
                if (omega and (pc,target,kind)==(0x3124e8e,0x3124e98,'jump')
                        and b'03124e93 CALL 0x3113cd0' in unit
                        and b'03124e46 JMP dword ptr [EAX*0x4 + 0x3124e98]' in unit):
                    counts['nonreturn_table']+=1
                else:
                    missing.add((pc,target,kind))
        if actual!=set(expected):
            raise ValueError(f'{file}: manifest/definition mismatch {sorted(actual^set(expected))[:8]}')
    if src.name=='launcher':
        table=LAUNCH.findall((src/'main.cpp').read_bytes())
        if [(int(a),int(b,16)) for a,b in table]!=[(pc,pc) for pc in sorted(pcs)]:
            raise ValueError('stale launcher dispatcher')
    if src.name=='main':
        profile='yuri' if omega else src.parent.name
        for root in REQUIRED.get(profile,()):
            if root not in pcs:
                missing.add((0,root,'voxel' if root in RENDERERS[profile] else 'callback'))
    coverage=src/'coverage.json'
    if coverage.exists():
        for root in json.loads(coverage.read_bytes())['roots']:
            if root not in pcs:
                missing.add((0,root,'callback'))
    return dict(blocks=len(pcs),**counts,missing=[(hex(a),hex(b),k) for a,b,k in sorted(missing)],
                **({'computed':computed} if details else {}))


def require_complete(src):
    report=audit(src)
    if report['missing']:
        raise ValueError(f"{src}: unresolved AOT targets: {report['missing'][:8]}")
    return report


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kit',type=Path)
    parser.add_argument('--report',type=Path)
    args=parser.parse_args()
    results={}
    for path in sorted((args.kit/'src').glob('*/*/manifest.json')):
        key=str(path.parent.relative_to(args.kit/'src'))
        result=audit(path.parent, bool(args.report))
        results[key]=result
        print(key, {k:v for k,v in result.items() if k not in ('missing','computed')},
              'missing:',len(result['missing']),result['missing'][:3],flush=True)
    if args.report:
        args.report.write_text(json.dumps(results,indent=2))
    if not results or any(r['missing'] for r in results.values()):
        raise SystemExit(1)
