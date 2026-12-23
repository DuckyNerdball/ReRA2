#include "ddraw_blit.hpp"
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
    static auto id=pool.create(4,3,2,Format::rgb565);
    static bool again=false;
    if(again){
        Blitter<Heap> blit{pool};
        U back=pool.create(4,3,2,Format::rgb565);
        U source=pool.create(4,3,2,Format::index8);
        Blitter<Heap>::Palette colors{};
        colors[1]=0x07e0;
        Rect all{0,0,3,2};
        if(!back||!source||blit.copy(back,0,0,id,all)||blit.fill(source,all,1)
           ||blit.fill(source,{2,0,3,1},0)||blit.copy(back,-1,0,source,all,0,&colors)
           ||blit.flip(id,back)||pool.lock(id,all,desc))return 0;
        pool.release(source);pool.release(back);
        return pool.unlock(id,desc[9])?0:U(uintptr_t(desc));
    }
    again=true;
    if(!id||pool.lock(id,{0,0,3,2},desc))return 0;
    uint16_t data[]={0xf800,0x07e0,0x001f,0xdead,0xffff,0,0xc3ab,0xbeef};
    std::memcpy(heap.ptr(desc[9],16),data,16);
    return pool.unlock(id,desc[9])?0:U(uintptr_t(desc));
}
