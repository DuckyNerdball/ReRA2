#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);

void omegaEnter(X86*,unsigned);
void fn_004ac2b0(X86 *RECOMP_CTX c) {
    {   /* 004ac2b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ac2b1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 004ac2b3 MOV EAX,dword ptr [ESI] */
    {   /* 004ac2b5 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ac2b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4ac2b8u) return;
    }
    c->eip = 0x4ac2b5u; recomp_jump(c, 0x4ac2b8u); return;
}
void fn_004ac2b8(X86 *RECOMP_CTX c) {
    {   /* 004ac2b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ac2bau; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2ba JE 0x4ac302 */
    c->eip = 0x4ac2bau; recomp_jump(c, 0x4ac2bcu); return;
}
void fn_004ac2bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ac2bc MOV ECX,EAX */
    {   /* 004ac2be CALL 0x50b6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ac2c3u);
        recomp_call(c, 0x50b6f0u);
        if (c->eip != 0x4ac2c3u) return;
    }
    c->eip = 0x4ac2beu; recomp_jump(c, 0x4ac2c3u); return;
}
void fn_004ac2c3(X86 *RECOMP_CTX c) {
    {   /* 004ac2c3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ac2c5u; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2c5 JE 0x4ac302 */
    c->eip = 0x4ac2c5u; recomp_jump(c, 0x4ac2c7u); return;
}
void fn_004ac2c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ac2c7 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ac2c9 MOV ECX,ESI */
    {   /* 004ac2cb CALL dword ptr [EDX + 0x138] */
        uint32_t t_ = rd32((c->r[2] + 0x138u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ac2d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4ac2d1u) return;
    }
    c->eip = 0x4ac2cbu; recomp_jump(c, 0x4ac2d1u); return;
}
void fn_004ac2d1(X86 *RECOMP_CTX c) {
    {   /* 004ac2d1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ac2d3u; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2d3 JE 0x4ac302 */
    c->eip = 0x4ac2d3u; recomp_jump(c, 0x4ac2d5u); return;
}
void fn_004ac2d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ac2d5 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ac2d7 MOV ECX,ESI */
    {   /* 004ac2d9 CALL dword ptr [EAX + 0x13c] */
        uint32_t t_ = rd32((c->r[0] + 0x13cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ac2dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4ac2dfu) return;
    }
    c->eip = 0x4ac2d9u; recomp_jump(c, 0x4ac2dfu); return;
}
void fn_004ac2df(X86 *RECOMP_CTX c) {
    {   /* 004ac2df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ac2e1u; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2e1 JE 0x4ac302 */
    c->eip = 0x4ac2e1u; recomp_jump(c, 0x4ac2e3u); return;
}
void fn_004ac2e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x81u))) & 0xffu);  /* 004ac2e3 MOV AL,byte ptr [ESI + 0x81] */
    {   /* 004ac2e9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ac2ebu; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2eb JNE 0x4ac302 */
    c->eip = 0x4ac2ebu; recomp_jump(c, 0x4ac2edu); return;
}
void fn_004ac2ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ac2ed MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ac2ef MOV ECX,ESI */
    {   /* 004ac2f1 CALL dword ptr [EDX + 0x14c] */
        uint32_t t_ = rd32((c->r[2] + 0x14cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ac2f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4ac2f7u) return;
    }
    c->eip = 0x4ac2f1u; recomp_jump(c, 0x4ac2f7u); return;
}
void fn_004ac2f7(X86 *RECOMP_CTX c) {
    {   /* 004ac2f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ac2f9u; recomp_jump(c, 0x4ac302u); return; }  /* 004ac2f9 JE 0x4ac302 */
    c->eip = 0x4ac2f9u; recomp_jump(c, 0x4ac2fbu); return;
}
void fn_004ac2fb(X86 *RECOMP_CTX c) {
    wr8(0x822cf2u, (uint8_t)(0x0u));  /* 004ac2fb MOV byte ptr [0x822cf2],0x0 */
    {   /* 004ac302 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ac303 RET */
}
void fn_004ac302(X86 *RECOMP_CTX c) {
    {   /* 004ac302 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ac303 RET */
}