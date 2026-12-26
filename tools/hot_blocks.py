"""Profile-guided dispatch for the offline browser build."""
import re

# Most frequently executed guest blocks during a sov05u.map draw sample.
HOT = {
    0x4861e7,0x4861ea,0x4861f4,0x48652e,0x48654f,0x4888c9,0x4888d9,0x488912,
    0x488928,0x488938,0x48b184,0x48b1bb,0x48b1d6,0x48b20e,0x48b21f,0x48b22d,
    0x548070,0x548084,0x54808b,0x5480a5,0x79816d,0x7981e8,
}


# SOV01T, 10,000 E2. Include complete loop bodies between sampled exits.
ARMY_HOT = {
    0x40abf0,0x40ac06,0x40ac0d,0x40ac12,0x40ac18,0x40ac1d,0x40ac1f,
    0x40ac24,0x40ac26,0x40ac37,0x40ac3f,0x40ac46,0x40ac4c,0x40ac63,0x40ac6e,
    0x40ac73,0x40ac7a,0x40ac80,0x40ce03,0x40ce07,0x4ce273,0x4ce277,
    0x594770,0x59477b,0x594781,0x5d3bd0,0x5d3bdb,0x5d3bdf,0x5d3bef,
    0x5d3bf7,0x5d3bfe,0x5d3c02,0x5d3c08,0x5d3c10,0x5d3c1e,0x5d3c23,
    0x6d2da4,0x6d2ed0,0x6d2ed4,0x6d2ed6,0x6d2edc,0x6d2ee4,0x6d2eea,
    0x6d2ef2,0x6d2efa,0x6d2f00,0x6d2f08,0x6d2f0e,
}


# SOV01 object removal walks the abstract object list. The infantry handler
# calls each base implementation. Guard every virtual call and return by
# the EIP computed by the translated block, including uncommon receivers.
ARMY_RANGES = (
    (0x674ea0,0x674fef),  # Common to fresh and resumed SOV01 loading.
    (0x4c8460,0x4c86c9), (0x501cb0,0x501cd8), (0x636ba0,0x636be9),
    (0x6d2d10,0x6d3038), (0x468a70,0x468a8a),
)
DETACH_EDGES = {
    0x6ecc07:0x501cb0, 0x501cd5:0x6ecc17, 0x4c86b6:0x501cc3, 0x4c86c1:0x501cc3,
    0x6d3030:0x4c8478, 0x636be5:0x6d2d28, 0x636bda:0x6d2d28, 0x5d3c08:0x636bb4,
    0x6d2e9d:0x41b410, 0x41b410:0x6d2ea7,
}


def army_blocks(parts):
    points = set(DETACH_EDGES) | set(DETACH_EDGES.values())
    return ARMY_HOT | {pc for pcs in parts.values() for pc in pcs
                       if pc in points or any(a<=pc<b for a,b in ARMY_RANGES)}


# Yuri ALL07SMD, sampled at translated block slice boundaries during redraw.
# Include intermediate branch targets so pixel loops stay inside the dispatcher.
YURI_HOT = {
    0x4912d7,0x4912da,0x4912e4,0x494baa,0x494bb9,0x494bc9,0x494bd7,
    0x498094,0x498098,0x4980a7,0x4980cb,0x4980e6,0x49811a,0x49811e,
    0x498121,0x49812c,0x49812f,0x49813a,0x49813d,
    0x5657a0,0x5657b4,0x5657bb,0x5657c8,0x5657d5,
    0x568300,0x56831a,0x568324,0x56832a,0x568337,
    0x7dfa1b,0x7dfa2d,0x7dfa3d,0x7dfa53,0x7dfa60,0x7dfa79,0x7dfa80,0x7dfa93,0x7dfabe,
}


def replace_once(text, before, after):
    if text.count(before)!=1:
        raise ValueError('unexpected translation template: '+before)
    return text.replace(before,after)


def specialize(src, parts, main, kit, work, hot=HOT):
    # No dirty range or store watch is armed in the browser runtime. Make that
    # invariant visible to each translation unit without changing the core kit.
    header = (kit/'x86.h').read_text()
    for var in ('g_watch_len','g_dirty_count'):
        header = replace_once(header, f'extern uint32_t {var};', f'static constexpr uint32_t {var} = 0;')
    (work/'x86.h').write_text(header)
    main = replace_once(main, 'recomp_frame_watch, g_dirty_count, g_watch_len, g_watch_base',
                        'recomp_frame_watch, g_watch_base')
    helpers = ['#include <setjmp.h>']
    for name in ('recomp_jump','recomp_call','recomp_shim_call'):
        if f'void {name}(X86 *c, uint32_t target) {{ c->eip = target; }}' not in main:
            raise ValueError('changed dispatch helper '+name)
        helpers.append(f'#define {name}(c,t) ((c)->eip=(t))')
    functions, cases = [], []
    for name, pcs in parts.items():
        text = (src/name).read_text()
        (work/name).write_text(replace_once(text,'#include <setjmp.h>', '\n'.join(helpers)))
        for pc in sorted(hot.intersection(pcs)):
            signature = f'void fn_{pc:08x}('
            start = text.index(signature)
            body = text[start:text.index('\n}',start)+2]
            functions.append(body.replace(signature, f'static __attribute__((always_inline)) inline void hot_{pc:08x}('))
            cases.append(f'case {pc}: L{pc}: hot_{pc:08x}(&cpu); previous={pc};')
            # Charge every block exactly once, including direct backedges.
            # An indirect exit or exhausted budget rejoins the ordinary loop.
            targets = {int(t,16) for t in re.findall(r'recomp_jump\(c, 0x([0-9a-f]+)u\)',body)}
            if 0x6ecc07 in hot:
                targets.update(int(t,16) for t in re.findall(r'recomp_call\(c, 0x([0-9a-f]+)u\)',body))
                if pc in DETACH_EDGES:
                    targets.add(DETACH_EDGES[pc])
            for target in sorted(hot.intersection(targets)):
                cases.append(f'if(i<8191 && cpu.eip=={target}) {{++i;goto L{target};}}')
            cases.append('continue;')
    if len(functions)!=len(hot) or 'for (int i=0; i<8192; ++i)' not in main:
        raise ValueError('incompatible build or dispatch budget')
    if not hot:
        (work/'main.cpp').write_text(main)
        return
    main = replace_once(main, '#define cpu','\n'.join(functions)+'\n#define cpu')
    main = replace_once(main,'        struct Block {',
                        '        switch(pc){\n'+'\n'.join(cases)+'\n        }\n        struct Block {')
    (work/'main.cpp').write_text(main)
