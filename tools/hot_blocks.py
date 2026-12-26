"""Profile-guided dispatch for the offline RA2 browser build."""
import re

# Most frequently executed guest blocks during a sov05u.map draw sample.
HOT = {
    0x4861e7,0x4861ea,0x4861f4,0x48652e,0x48654f,0x4888c9,0x4888d9,0x488912,
    0x488928,0x488938,0x48b184,0x48b1bb,0x48b1d6,0x48b20e,0x48b21f,0x48b22d,
    0x548070,0x548084,0x54808b,0x5480a5,0x79816d,0x7981e8,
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
