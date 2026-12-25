// DirectDraw surfaces use a dedicated region of the game's linear memory.
#include "ddraw_blit.hpp"
#include <map>
extern "C" uint8_t *g_mem;
using namespace guest_ddraw;

// Older generated modules initialize only g_mem and use the original bound.
static uint32_t capacity = 224u << 20;
extern "C" uint32_t guestCapacity() { return capacity; }
extern "C" void setGuestCapacity(uint32_t bytes) { capacity = bytes; }

struct GuestHeap {
    std::map<U,U> spans{{0x4000000,0x4000000}}, live;
    uint8_t *ptr(U p,U n) { return p>=65536 && uint64_t(p)+n<=capacity ? g_mem+p : nullptr; }
    U alloc(U n) {
        if (!n || n>0x4000000) return 0;
        n=(n+15)&~15u;
        for(auto [p,len]:spans) if(len>=n){
            spans.erase(p);
            if(len>n) spans.emplace(p+n,len-n);
            live.emplace(p,n);
            return p;
        }
        return 0;
    }
    void free(U p) {
        U n=live.at(p);
        live.erase(p);
        auto i=spans.lower_bound(p);
        if(i!=spans.end() && i->first==p+n){
            n+=i->second;
            i=spans.erase(i);
        }
        if(i!=spans.begin()){
            --i;
            if(i->first+i->second==p){i->second+=n;return;}
        }
        spans.emplace(p,n);
    }
};
static GuestHeap heap;
static Surfaces surfaces(heap);
static Blitter<GuestHeap> blitter{surfaces};
extern "C" {
U ddCreate(U table,U width,U height,U bpp){
    return surfaces.create(table,width,height,Format(bpp/8));
}
U ddInvoke(U slot,U stack,U count){
    U args[5]{};
    auto p=heap.ptr(stack,sizeof args);
    if(!p||count>5)return invalid;
    std::memcpy(args,p,count*4);
    return surfaces.invoke(slot,args,count);
}
U ddPixels(U id){
    auto s=surfaces.get(id);
    return s?s->pixels:0;
}
U ddFill(U id,U x,U y,U right,U bottom,U color){
    return blitter.fill(id,{x,y,right,bottom},color);
}
U ddCopy(U dst,int x,int y,U src,U left,U top,U right,U bottom,int key){
    return blitter.copy(dst,x,y,src,{left,top,right,bottom},key);
}
U ddFlip(U dst,U src){return blitter.flip(dst,src);}
}
