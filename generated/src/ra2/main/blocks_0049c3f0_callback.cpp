#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_0049c3f0(X86 *RECOMP_CTX c) {
    {   /* 0049c3f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049c3f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0049c3f2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0049c3f3 MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0049c3f5 MOV EAX,dword ptr [EDI] */
    {   /* 0049c3f7 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49c3fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x49c3fau) return;
    }
    c->eip = 0x49c3f7u; recomp_jump(c, 0x49c3fau); return;
}
void fn_0049c3fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049c3fa MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049c3fc MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 0049c3fe MOV EBX,EAX */
    {   /* 0049c400 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x49c403u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x49c403u) return;
    }
    c->eip = 0x49c400u; recomp_jump(c, 0x49c403u); return;
}
void fn_0049c403(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0049c403 MOV ESI,EAX */
    {   /* 0049c405 SUB ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049c408 NEG ESI */
        uint32_t b_ = c->r[6], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049c40a SBB ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = ~c->r[6];  /* 0049c40c NOT ESI */
    {   /* 0049c40e AND ESI,EDI */
        uint32_t r_ = (c->r[6] & c->r[7]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049c410 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c412u; recomp_jump(c, 0x49c481u); return; }  /* 0049c412 JE 0x49c481 */
    c->eip = 0x49c412u; recomp_jump(c, 0x49c414u); return;
}
void fn_0049c414(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0049c414 MOV ECX,EBX */
    {   /* 0049c416 CALL 0x4f52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x49c41bu);
        recomp_call(c, 0x4f52b0u);
        if (c->eip != 0x49c41bu) return;
    }
    c->eip = 0x49c416u; recomp_jump(c, 0x49c41bu); return;
}
void fn_0049c41b(X86 *RECOMP_CTX c) {
    {   /* 0049c41b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c41du; recomp_jump(c, 0x49c481u); return; }  /* 0049c41d JE 0x49c481 */
    c->eip = 0x49c41du; recomp_jump(c, 0x49c41fu); return;
}
void fn_0049c41f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0049c41f MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049c421 MOV ECX,EDI */
    {   /* 0049c423 CALL dword ptr [EAX + 0x130] */
        uint32_t t_ = rd32((c->r[0] + 0x130u));
        c->r[4] -= 4; wr32(c->r[4], 0x49c429u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x49c429u) return;
    }
    c->eip = 0x49c423u; recomp_jump(c, 0x49c429u); return;
}
void fn_0049c429(X86 *RECOMP_CTX c) {
    {   /* 0049c429 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c42bu; recomp_jump(c, 0x49c481u); return; }  /* 0049c42b JE 0x49c481 */
    c->eip = 0x49c42bu; recomp_jump(c, 0x49c42du); return;
}
void fn_0049c42d(X86 *RECOMP_CTX c) {
    {   /* 0049c42d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c42fu; recomp_jump(c, 0x49c465u); return; }  /* 0049c42f JE 0x49c465 */
    c->eip = 0x49c42fu; recomp_jump(c, 0x49c431u); return;
}
void fn_0049c431(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x418u));  /* 0049c431 MOV ESI,dword ptr [ESI + 0x418] */
    c->r[0] = rd32((c->r[6] + 0x3ccu));  /* 0049c437 MOV EAX,dword ptr [ESI + 0x3cc] */
    {   /* 0049c43d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c43fu; recomp_jump(c, 0x49c481u); return; }  /* 0049c43f JE 0x49c481 */
    c->eip = 0x49c43fu; recomp_jump(c, 0x49c441u); return;
}
void fn_0049c441(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x839848u);  /* 0049c441 MOV ECX,dword ptr [0x839848] */
    {   /* 0049c447 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[1] + 0x7d8u));  /* 0049c449 MOV EDX,dword ptr [ECX + 0x7d8] */
    {   /* 0049c44f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x49c451u; recomp_jump(c, 0x49c465u); return; }  /* 0049c451 JLE 0x49c465 */
    c->eip = 0x49c451u; recomp_jump(c, 0x49c453u); return;
}
void fn_0049c453(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x7ccu));  /* 0049c453 MOV ECX,dword ptr [ECX + 0x7cc] */
    {   /* 0049c459 CMP dword ptr [ECX],ESI */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c45bu; recomp_jump(c, 0x49c481u); return; }  /* 0049c45b JE 0x49c481 */
    c->eip = 0x49c45bu; recomp_jump(c, 0x49c45du); return;
}
void fn_0049c459(X86 *RECOMP_CTX c) {
    {   /* 0049c459 CMP dword ptr [ECX],ESI */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c45bu; recomp_jump(c, 0x49c481u); return; }  /* 0049c45b JE 0x49c481 */
    c->eip = 0x49c45bu; recomp_jump(c, 0x49c45du); return;
}
void fn_0049c45d(X86 *RECOMP_CTX c) {
    {   /* 0049c45d INC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049c45e ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0049c461 CMP EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x49c463u; recomp_jump(c, 0x49c459u); return; }  /* 0049c463 JL 0x49c459 */
    c->eip = 0x49c463u; recomp_jump(c, 0x49c465u); return;
}
void fn_0049c465(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x76u))) & 0xffu);  /* 0049c465 MOV AL,byte ptr [EDI + 0x76] */
    {   /* 0049c468 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x49c46au; recomp_jump(c, 0x49c481u); return; }  /* 0049c46a JNE 0x49c481 */
    c->eip = 0x49c46au; recomp_jump(c, 0x49c46cu); return;
}
void fn_0049c46c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0049c46c MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0049c46e MOV ECX,EDI */
    {   /* 0049c470 CALL dword ptr [EDX + 0x140] */
        uint32_t t_ = rd32((c->r[2] + 0x140u));
        c->r[4] -= 4; wr32(c->r[4], 0x49c476u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x49c476u) return;
    }
    c->eip = 0x49c470u; recomp_jump(c, 0x49c476u); return;
}
void fn_0049c476(X86 *RECOMP_CTX c) {
    {   /* 0049c476 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x49c478u; recomp_jump(c, 0x49c481u); return; }  /* 0049c478 JE 0x49c481 */
    c->eip = 0x49c478u; recomp_jump(c, 0x49c47au); return;
}
void fn_0049c47a(X86 *RECOMP_CTX c) {
    wr8(0x7d88d6u, (uint8_t)(0x0u));  /* 0049c47a MOV byte ptr [0x7d88d6],0x0 */
    {   /* 0049c481 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049c482 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049c483 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049c484 RET */
}
void fn_0049c481(X86 *RECOMP_CTX c) {
    {   /* 0049c481 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0049c482 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0049c483 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0049c484 RET */
}