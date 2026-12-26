
// Host-side data only. A generation identifies one call to 0x427370.
// Count repeated candidate cells without changing any guest decisions.
namespace {
struct Visit {
    uint32_t search, cell, result, expanded;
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
    pending=c->r[3];
    pendingSearch=searches;
    ++checks;
    if (++callCount>maxChecks) maxChecks=callCount;
    if (rd32(rd32(rd32(c->r[4]+0x68))+0x194)==0x503190) ++infantry;
}
void path_result(X86 *c) {
    if (!waiting || pendingSearch!=searches) { ++invalid; return; }
    waiting=false;
    Visit &v=visit(pending);
    if (v.search==searches) {
        if (v.cell!=pending) ++invalid;
        else {
            ++revisits;
            if (v.result!=c->r[0]) ++disagreements;
        }
    }
    v.search=searches;
    v.cell=pending;
    v.result=c->r[0];
}
extern "C" uint32_t pathStats(uint32_t i) {
    const uint32_t values[]={searches,expanded,repeated,checks,revisits,disagreements,
                             maxChecks,invalid,infantry,waiting};
    return i<sizeof(values)/sizeof(*values) ? values[i] : 0;
}
