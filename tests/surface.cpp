#include "guest_ddraw.hpp"
#include <cstdlib>
using namespace guest_ddraw;
struct Heap {
    U alloc(U n){return U(uintptr_t(std::malloc(n)));}
    void free(U p){std::free((void*)uintptr_t(p));}
    unsigned char *ptr(U p,U){return (unsigned char*)uintptr_t(p);}
};
static Heap heap;
static Surfaces pool(heap);
extern "C" U fixture(){
    static U desc[27]={108};
    auto id=pool.create(4,3,2,Format::rgb565);
    if(!id||pool.lock(id,{0,0,3,2},desc))return 0;
    uint16_t data[]={0xf800,0x07e0,0x001f,0xdead,0xffff,0,0xc3ab,0xbeef};
    std::memcpy(heap.ptr(desc[9],16),data,16);
    return pool.unlock(id,desc[9])?0:U(uintptr_t(desc));
}
