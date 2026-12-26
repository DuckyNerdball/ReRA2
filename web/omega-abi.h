// Guest-only callback frames. Layout follows REGISTERS in YRpp/Syringe.h.
// cdecl leaves the argument on the guest stack. Nesting stays local to it.
#include "x86.h"
struct OmegaBinding { uint32_t site, entry; };
extern const OmegaBinding omegaBindings[];
extern const unsigned omegaCount;
void omegaEnter(X86 *c, unsigned index) {
    const uint32_t snapshot = c->r[R_ESP] - 40;
    wr32(snapshot,omegaBindings[index].site);
    wr32(snapshot+4,x86_get_eflags(c));
    for(unsigned i=0;i<8;i++) wr32(snapshot+36-4*i,c->r[i]);
    wr32(snapshot-4,index);
    wr32(snapshot-8,snapshot);
    wr32(snapshot-12,0x20520);
    c->r[R_ESP]=snapshot-12;
    c->eip=omegaBindings[index].entry;
}
void fn_00020520(X86 *c) {
    const auto result=c->r[R_EAX];
    const auto snapshot=c->r[R_ESP]+8;
    // A cdecl callee is free to overwrite its argument slot.
    if(rd32(snapshot-4)>=omegaCount)__builtin_trap();
    const auto next=rd32(snapshot-4)+1;
    const auto site=rd32(snapshot);
    for(unsigned i=0;i<8;i++)c->r[i]=rd32(snapshot+36-4*i);
    x86_set_eflags(c,rd32(snapshot+4));
    if(result)c->eip=result;
    else if(omegaBindings[next].site==site)omegaEnter(c,next);
    else c->eip=site+0x5000000; // private dispatch alias for the unchanged block
}
