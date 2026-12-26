// Diagnostic only. Count exact key matches, never substitute a guest result.
namespace {
struct Query {
    uint32_t target, direction, level, source, mode, object;
};
struct Slot { Query key; uint32_t result, epoch; };
Slot table[2][1<<17];
Query pending;
uint32_t stats[10], epoch=1, started;
uint32_t mix(uint32_t x) {
    x ^= x>>16; x *= 0x7feb352du; x ^= x>>15; x *= 0x846ca68bu;
    return x^(x>>16);
}
void observe(const Query &q, uint32_t result, unsigned strict) {
    uint32_t hash=q.target*31u + q.direction;
    hash=hash*31u+q.level;
    hash=hash*31u+q.source;
    hash=hash*31u+q.mode;
    if(strict) hash=hash*31u+q.object;
    Slot &s=table[strict][mix(hash)&0x1ffff];
    const Query &k=s.key;
    if(s.epoch==epoch){
        if(k.target==q.target && k.direction==q.direction && k.level==q.level &&
           k.source==q.source && k.mode==q.mode && (!strict || k.object==q.object)){
            ++stats[2+3*strict];
            if(s.result!=result) ++stats[3+3*strict];
            if(k.object!=q.object){
                ++stats[8];
                if(s.result!=result) ++stats[9];
            }
        }else ++stats[4+3*strict];
    }
    s={q,result,epoch};
}
}
void reuse_begin(X86 *c){
    if(started) ++stats[1];
    started=epoch;
    uint32_t sp=c->r[4], base=c->r[6];
    pending={c->r[3],rd32(sp+0x18),rd32(base+0x30),rd32(rd32(sp+0x20)),
             (c->r[0]&0xffffff00u)|rd8(base+8),rd32(sp+0x68)};
}
void reuse_end(X86 *c){
    if(!started) ++stats[1];
    else if(started==epoch && rd32(rd32(pending.object)+0x194)==0x503190){
        ++stats[0];
        observe(pending,c->r[0],0);
        observe(pending,c->r[0],1);
    }
    started=0;
}
extern "C" uint32_t queryReuse(unsigned i){
    if(i<10) return stats[i];
    ++epoch;
    for(auto &v:stats) v=0;
    return 0;
}
