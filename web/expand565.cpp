// Browser-only RGB565 presenter. Keep a snapshot outside the guest arena:
// the primary surface can change as soon as the host returns from Present.
#include <stdint.h>
#include <wasm_simd128.h>

namespace {
constexpr unsigned capacity = 1920 * 1080;
alignas(16) uint32_t previous[capacity/2], rgba[capacity], dirty[4];

uint32_t color(uint32_t pixel) {
    uint32_t r=pixel>>11, g=(pixel>>5)&63, b=pixel&31;
    return 0xff000000u | (r<<3) | (r>>2) | (g<<10) | ((g>>4)<<8) | (b<<19) | ((b>>2)<<16);
}
}

extern "C" uint32_t *rgbaBuffer(unsigned pixels) {
    return pixels && pixels<=capacity ? rgba : nullptr;
}

// Coordinates here are in pixel pairs. JS verifies the pitch, input byte
// length and bounds before entering. A null result means no changed pairs.
extern "C" uint32_t *convertPairs(const uint32_t *src, unsigned stride, unsigned width,
                                  unsigned x0, unsigned y0, unsigned x1, unsigned y1, bool reset) {
    unsigned l=width,r=0,t=y1,b=0;
    for (unsigned y=y0; y<y1; ++y) {
        const auto *row=src+y*stride;
        auto *last=previous+y*width;
        auto *dest=rgba+2*y*width;
        unsigned x=x0;
        while (x<x1) {
            if (!reset && x+4<=x1 && !wasm_v128_any_true(wasm_v128_xor(
                    wasm_v128_load(row+x),wasm_v128_load(last+x)))) {
                x+=4;
                continue;
            }
            uint32_t word=row[x];
            if (reset || word!=last[x]) {
                last[x]=word;
                dest[2*x]=color(word&65535);
                dest[2*x+1]=color(word>>16);
                if (x<l) l=x;
                if (x>=r) r=x+1;
                if (y<t) t=y;
                b=y+1;
            }
            ++x;
        }
    }
    if (!r) return nullptr;
    dirty[0]=2*l; dirty[1]=t; dirty[2]=2*(r-l); dirty[3]=b-t;
    return dirty;
}
