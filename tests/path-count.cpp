
// Host-side data only. A generation identifies one call to 0x427370.
// Count repeated candidate cells without changing any guest decisions.
uint32_t pathStack, pathStores, pathEpoch, pathIndex;
namespace {
uint32_t startEpoch, startIndex, saved[5];
uint32_t stored, repeatStored, changedRegs, changedFlags, changedSaved, comparable, differentCost;

struct Visit {
    uint32_t search, cell, result, expanded, ecx, edx, flags, cost;
};
Visit visits[512*512];
uint32_t searches, expanded, repeated, checks, revisits, disagreements;
uint32_t callCount, maxChecks, pending, pendingSearch, invalid, infantry;
bool waiting;
Visit &visit(uint32_t cell) {
    uint32_t xy=rd32(cell+0x24);
    return visits[(xy & 511) | ((xy >> 7) & (511 << 9))];
}
}
void path_begin(X86*) {
    if (waiting) ++invalid;
    ++searches;
    callCount=0;
}
void path_expand(X86 *c) {
    ++expanded;
    Visit &v=visit(rd32(c->r[0]));
    if (v.expanded==searches) ++repeated;
    v.expanded=searches;
}
void path_query(X86 *c) {
    if (waiting || !searches) ++invalid;
    waiting=true;
    pathStack=c->r[4];
    pathStores=0;
    startEpoch=pathEpoch;
    startIndex=pathIndex;
    saved[0]=c->r[3];
    saved[1]=pathStack;
    saved[2]=c->r[5];
    saved[3]=c->r[6];
    saved[4]=rd32(pathStack+0x68);
    pending=c->r[3];
    pendingSearch=searches;
    ++checks;
    if (++callCount>maxChecks) maxChecks=callCount;
    if (rd32(rd32(rd32(c->r[4]+0x68))+0x194)==0x503190) ++infantry;
}
void path_result(X86 *c) {
    if (!waiting || pendingSearch!=searches) { ++invalid; return; }
    waiting=false;
    pathStack=0;
    if (pathStores) ++stored;
    for (unsigned j=0;j<5;++j) {
        if (saved[j]!=c->r[j+3]) { ++changedSaved; break; }
    }
    // Exclude calls crossing a host slice from block-count comparisons.
    uint32_t cost=startEpoch==pathEpoch ? pathIndex-startIndex : 0;
    uint32_t flags=x86_get_eflags(c);
    Visit &v=visit(pending);
    if (v.search==searches) {
        if (v.cell!=pending) ++invalid;
        else {
            ++revisits;
            if (pathStores) ++repeatStored;
            if (v.ecx!=c->r[1] || v.edx!=c->r[2]) ++changedRegs;
            if (v.flags!=flags) ++changedFlags;
            if (cost && v.cost) {
                ++comparable;
                if (cost!=v.cost) ++differentCost;
            }
            if (v.result!=c->r[0]) ++disagreements;
        }
    }
    v.ecx=c->r[1];
    v.edx=c->r[2];
    v.flags=flags;
    v.cost=cost;
    v.search=searches;
    v.cell=pending;
    v.result=c->r[0];
}
extern "C" uint32_t pathStats(uint32_t i) {
    const uint32_t values[]={searches,expanded,repeated,checks,revisits,disagreements,
                             maxChecks,invalid,infantry,waiting,stored,repeatStored,
                             changedRegs,changedFlags,changedSaved,comparable,differentCost};
    return i<sizeof(values)/sizeof(*values) ? values[i] : 0;
}
