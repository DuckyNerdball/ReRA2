// Browser-only RGB565 presenter. Keep a snapshot outside the guest arena:
// the primary surface can change as soon as the host returns from Present.
#include <stdint.h>
#include <wasm_simd128.h>

namespace {
constexpr unsigned capacity = 1920 * 1080;
alignas(16) uint32_t previous[capacity/2], rgba[capacity], dirty[4];

// Expand eight RGB565 pixels in parallel. Pack RG and BA in separate
// halfwords so the final two shuffles interleave them in canvas byte order.
void expand8(v128_t p, uint32_t *out) {
    auto mask=[](v128_t v, uint16_t bits) {
        return wasm_v128_and(v,wasm_u16x8_splat(bits));
    };
    auto red=wasm_v128_or(mask(wasm_u16x8_shr(p,8),0xf8),wasm_u16x8_shr(p,13));
    auto green=wasm_v128_or(mask(wasm_i16x8_shl(p,5),0xfc00),mask(wasm_u16x8_shr(p,1),0x300));
    auto blue=wasm_v128_or(mask(wasm_i16x8_shl(p,3),0xf8),mask(wasm_u16x8_shr(p,2),7));
    auto rg=wasm_v128_or(red,green);
    auto ba=wasm_v128_or(blue,wasm_u16x8_splat(0xff00));
    wasm_v128_store(out,wasm_i16x8_shuffle(rg,ba,0,8,1,9,2,10,3,11));
    wasm_v128_store(out+4,wasm_i16x8_shuffle(rg,ba,4,12,5,13,6,14,7,15));
}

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
            if (!reset && x+16<=x1) {
#ifdef RECOMP_OMEGA_CHAINS
                // During a pan most of the 32-pixel span changes. Two
                // endpoint differences establish its exact dirty bounds.
                if (row[x]!=last[x] && row[x+15]!=last[x+15]) {
                    for (unsigned i=0;i<16;i+=4) {
                        auto pixels=wasm_v128_load(row+x+i);
                        wasm_v128_store(last+x+i,pixels);
                        expand8(pixels,dest+2*(x+i));
                    }
                    if (x<l) l=x;
                    if (x+16>r) r=x+16;
                    if (y<t) t=y;
                    b=y+1;
                    x+=16;
                    continue;
                }
#endif
                auto changes=[&](unsigned i) {
                    return wasm_v128_xor(wasm_v128_load(row+i),wasm_v128_load(last+i));
                };
                if (!wasm_v128_any_true(changes(x)) &&
                    !wasm_v128_any_true(wasm_v128_or(changes(x+4),
                        wasm_v128_or(changes(x+8),changes(x+12))))) {
                    x+=16;
                    continue;
                }
            }
            if (x+4<=x1) {
                auto pixels=wasm_v128_load(row+x);
                auto diff=wasm_v128_xor(pixels,wasm_v128_load(last+x));
                if (!reset && !wasm_v128_any_true(diff)) {
                    x+=4;
                    continue;
                }
                // Rewriting unchanged lanes is safe within this rectangle.
                // Report only the span between the first and last changed pair.
                unsigned start=x, end=x+4;
                if (!reset && !wasm_i32x4_all_true(diff)) {
                    unsigned changed=wasm_i32x4_bitmask(wasm_i32x4_ne(diff,wasm_i32x4_splat(0)));
                    start+=__builtin_ctz(changed);
                    end=x+32-__builtin_clz(changed);
                }
                wasm_v128_store(last+x,pixels);
                expand8(pixels,dest+2*x);
                if (start<l) l=start;
                if (end>r) r=end;
                if (y<t) t=y;
                b=y+1;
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
