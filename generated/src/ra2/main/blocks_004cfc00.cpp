#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_004cfc00(X86 *RECOMP_CTX c) {
    {   /* 004cfc00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 004cfc01 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 004cfc05 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 004cfc06 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 004cfc0a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004cfc0b MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004cfc0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004cfc10 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004cfc14 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[3];  /* 004cfc16 MOV EDX,EBX */
    c->r[1] = c->r[6];  /* 004cfc18 MOV ECX,ESI */
    {   /* 004cfc1a CALL 0x5ffb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc1fu);
        recomp_call(c, 0x5ffb00u);
        if (c->eip != 0x4cfc1fu) return;
    }
    c->eip = 0x4cfc1au; recomp_jump(c, 0x4cfc1fu); return;
}
void fn_004cfc1f(X86 *RECOMP_CTX c) {
    {   /* 004cfc1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfc21u; recomp_jump(c, 0x4cffa0u); return; }  /* 004cfc21 JNE 0x4cffa0 */
    c->eip = 0x4cfc21u; recomp_jump(c, 0x4cfc27u); return;
}
void fn_004cfc27(X86 *RECOMP_CTX c) {
    {   /* 004cfc27 SUB EBX,0x111 */
        uint32_t a_ = c->r[3], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfc2du; recomp_jump(c, 0x4cff25u); return; }  /* 004cfc2d JE 0x4cff25 */
    c->eip = 0x4cfc2du; recomp_jump(c, 0x4cfc33u); return;
}
void fn_004cfc33(X86 *RECOMP_CTX c) {
    {   /* 004cfc33 SUB EBX,0x3 */
        uint32_t a_ = c->r[3], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfc36u; recomp_jump(c, 0x4cfe63u); return; }  /* 004cfc36 JE 0x4cfe63 */
    c->eip = 0x4cfc36u; recomp_jump(c, 0x4cfc3cu); return;
}
void fn_004cfc3c(X86 *RECOMP_CTX c) {
    {   /* 004cfc3c SUB EBX,0x383 */
        uint32_t a_ = c->r[3], b_ = 0x383u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfc42u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfc42 JNE 0x4cff9e */
    c->eip = 0x4cfc42u; recomp_jump(c, 0x4cfc48u); return;
}
void fn_004cfc48(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x79a49cu);  /* 004cfc48 MOV EBX,dword ptr [0x79a49c] */
    {   /* 004cfc4e PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc53 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc54 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc56u) return;
    }
    c->eip = 0x4cfc54u; recomp_jump(c, 0x4cfc56u); return;
}
void fn_004cfc56(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x79a4a0u);  /* 004cfc56 MOV EDI,dword ptr [0x79a4a0] */
    c->r[5] = c->r[0];  /* 004cfc5c MOV EBP,EAX */
    c->r[0] = rd32(0xa3d298u);  /* 004cfc5e MOV EAX,dword ptr [0xa3d298] */
    {   /* 004cfc63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfc65u; recomp_jump(c, 0x4cfc97u); return; }  /* 004cfc65 JNE 0x4cfc97 */
    c->eip = 0x4cfc65u; recomp_jump(c, 0x4cfc67u); return;
}
void fn_004cfc67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xa40d84u)) & 0xffu);  /* 004cfc67 MOV AL,byte ptr [0xa40d84] */
    {   /* 004cfc6c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfc6eu; recomp_jump(c, 0x4cfc97u); return; }  /* 004cfc6e JNE 0x4cfc97 */
    c->eip = 0x4cfc6eu; recomp_jump(c, 0x4cfc70u); return;
}
void fn_004cfc70(X86 *RECOMP_CTX c) {
    {   /* 004cfc70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc72 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0x79a498u);  /* 004cfc73 MOV EBP,dword ptr [0x79a498] */
    {   /* 004cfc79 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc7bu) return;
    }
    c->eip = 0x4cfc79u; recomp_jump(c, 0x4cfc7bu); return;
}
void fn_004cfc7b(X86 *RECOMP_CTX c) {
    {   /* 004cfc7b PUSH 0x714 */
        uint32_t v_ = 0x714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc81 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc83u) return;
    }
    c->eip = 0x4cfc81u; recomp_jump(c, 0x4cfc83u); return;
}
void fn_004cfc83(X86 *RECOMP_CTX c) {
    {   /* 004cfc83 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc86 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc88u) return;
    }
    c->eip = 0x4cfc86u; recomp_jump(c, 0x4cfc88u); return;
}
void fn_004cfc88(X86 *RECOMP_CTX c) {
    {   /* 004cfc88 PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc8e CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc90u) return;
    }
    c->eip = 0x4cfc8eu; recomp_jump(c, 0x4cfc90u); return;
}
void fn_004cfc90(X86 *RECOMP_CTX c) {
    {   /* 004cfc90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc93 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfc95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfc95u) return;
    }
    c->eip = 0x4cfc93u; recomp_jump(c, 0x4cfc95u); return;
}
void fn_004cfc95(X86 *RECOMP_CTX c) {
    c->eip = 0x4cfc95u; recomp_jump(c, 0x4cfcd4u); return;  /* 004cfc95 JMP 0x4cfcd4 */
}
void fn_004cfc97(X86 *RECOMP_CTX c) {
    {   /* 004cfc97 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfc99u; recomp_jump(c, 0x4cfcceu); return; }  /* 004cfc99 JE 0x4cfcce */
    c->eip = 0x4cfc99u; recomp_jump(c, 0x4cfc9bu); return;
}
void fn_004cfc9b(X86 *RECOMP_CTX c) {
    {   /* 004cfc9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfc9f PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfca4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfca5 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfca7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfca7u) return;
    }
    c->eip = 0x4cfca5u; recomp_jump(c, 0x4cfca7u); return;
}
void fn_004cfca7(X86 *RECOMP_CTX c) {
    {   /* 004cfca7 PUSH 0x60000 */
        uint32_t v_ = 0x60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcae PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcb3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcb4 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfcb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfcb6u) return;
    }
    c->eip = 0x4cfcb4u; recomp_jump(c, 0x4cfcb6u); return;
}
void fn_004cfcb6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa40b18u);  /* 004cfcb6 MOV EDX,dword ptr [0xa40b18] */
    c->r[0] = 0x6u;  /* 004cfcbc MOV EAX,0x6 */
    {   /* 004cfcc1 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfcc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcc4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcc6 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfccb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfccc CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfcceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfcceu) return;
    }
    c->eip = 0x4cfcccu; recomp_jump(c, 0x4cfcceu); return;
}
void fn_004cfcce(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0x79a498u);  /* 004cfcce MOV EBP,dword ptr [0x79a498] */
    c->r[0] = rd32(0xa3d548u);  /* 004cfcd4 MOV EAX,dword ptr [0xa3d548] */
    {   /* 004cfcd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfcdbu; recomp_jump(c, 0x4cfd04u); return; }  /* 004cfcdb JE 0x4cfd04 */
    c->eip = 0x4cfcdbu; recomp_jump(c, 0x4cfcddu); return;
}
void fn_004cfcd4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa3d548u);  /* 004cfcd4 MOV EAX,dword ptr [0xa3d548] */
    {   /* 004cfcd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfcdbu; recomp_jump(c, 0x4cfd04u); return; }  /* 004cfcdb JE 0x4cfd04 */
    c->eip = 0x4cfcdbu; recomp_jump(c, 0x4cfcddu); return;
}
void fn_004cfcdd(X86 *RECOMP_CTX c) {
    {   /* 004cfcdd PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfce2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfce3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfce5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfce5u) return;
    }
    c->eip = 0x4cfce3u; recomp_jump(c, 0x4cfce5u); return;
}
void fn_004cfce5(X86 *RECOMP_CTX c) {
    {   /* 004cfce5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfce7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfce8 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfceau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfceau) return;
    }
    c->eip = 0x4cfce8u; recomp_jump(c, 0x4cfceau); return;
}
void fn_004cfcea(X86 *RECOMP_CTX c) {
    {   /* 004cfcea PUSH 0x714 */
        uint32_t v_ = 0x714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcf0 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfcf2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfcf2u) return;
    }
    c->eip = 0x4cfcf0u; recomp_jump(c, 0x4cfcf2u); return;
}
void fn_004cfcf2(X86 *RECOMP_CTX c) {
    {   /* 004cfcf2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcf5 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfcf7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfcf7u) return;
    }
    c->eip = 0x4cfcf5u; recomp_jump(c, 0x4cfcf7u); return;
}
void fn_004cfcf7(X86 *RECOMP_CTX c) {
    {   /* 004cfcf7 PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcfc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfcfd CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfcffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfcffu) return;
    }
    c->eip = 0x4cfcfdu; recomp_jump(c, 0x4cfcffu); return;
}
void fn_004cfcff(X86 *RECOMP_CTX c) {
    {   /* 004cfcff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd02 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd04u) return;
    }
    c->eip = 0x4cfd02u; recomp_jump(c, 0x4cfd04u); return;
}
void fn_004cfd04(X86 *RECOMP_CTX c) {
    {   /* 004cfd04 PUSH 0x52a */
        uint32_t v_ = 0x52au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd0a CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd0cu) return;
    }
    c->eip = 0x4cfd0au; recomp_jump(c, 0x4cfd0cu); return;
}
void fn_004cfd0c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004cfd0c MOV EBP,EAX */
    {   /* 004cfd0e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfd10u; recomp_jump(c, 0x4cfd45u); return; }  /* 004cfd10 JE 0x4cfd45 */
    c->eip = 0x4cfd10u; recomp_jump(c, 0x4cfd12u); return;
}
void fn_004cfd12(X86 *RECOMP_CTX c) {
    {   /* 004cfd12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd16 PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd1b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd1c CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd1eu) return;
    }
    c->eip = 0x4cfd1cu; recomp_jump(c, 0x4cfd1eu); return;
}
void fn_004cfd1e(X86 *RECOMP_CTX c) {
    {   /* 004cfd1e PUSH 0x60000 */
        uint32_t v_ = 0x60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd23 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd25 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd2a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd2b CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd2du) return;
    }
    c->eip = 0x4cfd2bu; recomp_jump(c, 0x4cfd2du); return;
}
void fn_004cfd2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa40b24u);  /* 004cfd2d MOV EDX,dword ptr [0xa40b24] */
    c->r[1] = 0x6u;  /* 004cfd33 MOV ECX,0x6 */
    {   /* 004cfd38 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfd3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd3b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd3d PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd42 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd43 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd45u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd45u) return;
    }
    c->eip = 0x4cfd43u; recomp_jump(c, 0x4cfd45u); return;
}
void fn_004cfd45(X86 *RECOMP_CTX c) {
    {   /* 004cfd45 PUSH 0x52b */
        uint32_t v_ = 0x52bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd4a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd4b CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd4du) return;
    }
    c->eip = 0x4cfd4bu; recomp_jump(c, 0x4cfd4du); return;
}
void fn_004cfd4d(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004cfd4d MOV EBP,EAX */
    {   /* 004cfd4f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfd51u; recomp_jump(c, 0x4cfd7fu); return; }  /* 004cfd51 JE 0x4cfd7f */
    c->eip = 0x4cfd51u; recomp_jump(c, 0x4cfd53u); return;
}
void fn_004cfd53(X86 *RECOMP_CTX c) {
    {   /* 004cfd53 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd57 PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd5c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd5d CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd5fu) return;
    }
    c->eip = 0x4cfd5du; recomp_jump(c, 0x4cfd5fu); return;
}
void fn_004cfd5f(X86 *RECOMP_CTX c) {
    {   /* 004cfd5f PUSH 0x20000 */
        uint32_t v_ = 0x20000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd66 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd6b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd6c CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd6eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd6eu) return;
    }
    c->eip = 0x4cfd6cu; recomp_jump(c, 0x4cfd6eu); return;
}
void fn_004cfd6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa40b2cu);  /* 004cfd6e MOV EDX,dword ptr [0xa40b2c] */
    {   /* 004cfd74 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd77 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd7c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd7d CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd7fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd7fu) return;
    }
    c->eip = 0x4cfd7du; recomp_jump(c, 0x4cfd7fu); return;
}
void fn_004cfd7f(X86 *RECOMP_CTX c) {
    {   /* 004cfd7f PUSH 0x601 */
        uint32_t v_ = 0x601u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd85 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfd87u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfd87u) return;
    }
    c->eip = 0x4cfd85u; recomp_jump(c, 0x4cfd87u); return;
}
void fn_004cfd87(X86 *RECOMP_CTX c) {
    {   /* 004cfd87 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfd89u; recomp_jump(c, 0x4cfda3u); return; }  /* 004cfd89 JE 0x4cfda3 */
    c->eip = 0x4cfd89u; recomp_jump(c, 0x4cfd8bu); return;
}
void fn_004cfd8b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xa40b32u)) & 0xffu);  /* 004cfd8b MOV DL,byte ptr [0xa40b32] */
    {   /* 004cfd91 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfd93 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004cfd95 SETNE CL */
    {   /* 004cfd98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfd9b PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfda0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfda1 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfda3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfda3u) return;
    }
    c->eip = 0x4cfda1u; recomp_jump(c, 0x4cfda3u); return;
}
void fn_004cfda3(X86 *RECOMP_CTX c) {
    {   /* 004cfda3 PUSH 0x604 */
        uint32_t v_ = 0x604u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfda8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfda9 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfdabu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfdabu) return;
    }
    c->eip = 0x4cfda9u; recomp_jump(c, 0x4cfdabu); return;
}
void fn_004cfdab(X86 *RECOMP_CTX c) {
    {   /* 004cfdab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfdadu; recomp_jump(c, 0x4cfdc7u); return; }  /* 004cfdad JE 0x4cfdc7 */
    c->eip = 0x4cfdadu; recomp_jump(c, 0x4cfdafu); return;
}
void fn_004cfdaf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xa40b33u)) & 0xffu);  /* 004cfdaf MOV CL,byte ptr [0xa40b33] */
    {   /* 004cfdb5 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfdb7 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004cfdb9 SETNE DL */
    {   /* 004cfdbc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdbe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdbf PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdc5 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfdc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfdc7u) return;
    }
    c->eip = 0x4cfdc5u; recomp_jump(c, 0x4cfdc7u); return;
}
void fn_004cfdc7(X86 *RECOMP_CTX c) {
    {   /* 004cfdc7 PUSH 0x602 */
        uint32_t v_ = 0x602u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdcc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdcd CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfdcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfdcfu) return;
    }
    c->eip = 0x4cfdcdu; recomp_jump(c, 0x4cfdcfu); return;
}
void fn_004cfdcf(X86 *RECOMP_CTX c) {
    {   /* 004cfdcf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfdd1u; recomp_jump(c, 0x4cfdebu); return; }  /* 004cfdd1 JE 0x4cfdeb */
    c->eip = 0x4cfdd1u; recomp_jump(c, 0x4cfdd3u); return;
}
void fn_004cfdd3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xa40b34u)) & 0xffu);  /* 004cfdd3 MOV DL,byte ptr [0xa40b34] */
    {   /* 004cfdd9 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfddb TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004cfddd SETNE CL */
    {   /* 004cfde0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfde2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfde3 PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfde8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfde9 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfdebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfdebu) return;
    }
    c->eip = 0x4cfde9u; recomp_jump(c, 0x4cfdebu); return;
}
void fn_004cfdeb(X86 *RECOMP_CTX c) {
    {   /* 004cfdeb CMP byte ptr [0xa40958],0x1 */
        uint32_t ad_ = 0xa40958u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfdf2u; recomp_jump(c, 0x4cfe1cu); return; }  /* 004cfdf2 JNE 0x4cfe1c */
    c->eip = 0x4cfdf2u; recomp_jump(c, 0x4cfdf4u); return;
}
void fn_004cfdf4(X86 *RECOMP_CTX c) {
    {   /* 004cfdf4 PUSH 0x52d */
        uint32_t v_ = 0x52du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdf9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfdfa CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfdfcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfdfcu) return;
    }
    c->eip = 0x4cfdfau; recomp_jump(c, 0x4cfdfcu); return;
}
void fn_004cfdfc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004cfdfc MOV ESI,EAX */
    {   /* 004cfdfe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfe00u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfe00 JE 0x4cff9e */
    c->eip = 0x4cfe00u; recomp_jump(c, 0x4cfe06u); return;
}
void fn_004cfe06(X86 *RECOMP_CTX c) {
    {   /* 004cfe06 CALL 0x406f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe0bu);
        recomp_call(c, 0x406f30u);
        if (c->eip != 0x4cfe0bu) return;
    }
    c->eip = 0x4cfe06u; recomp_jump(c, 0x4cfe0bu); return;
}
void fn_004cfe0b(X86 *RECOMP_CTX c) {
    {   /* 004cfe0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe0c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe0d CALL dword ptr [0x79a490] */
        uint32_t t_ = rd32(0x79a490u);
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe13u) return;
    }
    c->eip = 0x4cfe0du; recomp_jump(c, 0x4cfe13u); return;
}
void fn_004cfe13(X86 *RECOMP_CTX c) {
    {   /* 004cfe13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cfe14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cfe15 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cfe16 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfe18 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cfe19 RET 0x10 */
}
void fn_004cfe1c(X86 *RECOMP_CTX c) {
    {   /* 004cfe1c PUSH 0x50f */
        uint32_t v_ = 0x50fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe22 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe24u) return;
    }
    c->eip = 0x4cfe22u; recomp_jump(c, 0x4cfe24u); return;
}
void fn_004cfe24(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004cfe24 MOV ESI,EAX */
    {   /* 004cfe26 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfe28u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfe28 JE 0x4cff9e */
    c->eip = 0x4cfe28u; recomp_jump(c, 0x4cfe2eu); return;
}
void fn_004cfe2e(X86 *RECOMP_CTX c) {
    {   /* 004cfe2e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe32 PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe37 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe38 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe3au) return;
    }
    c->eip = 0x4cfe38u; recomp_jump(c, 0x4cfe3au); return;
}
void fn_004cfe3a(X86 *RECOMP_CTX c) {
    {   /* 004cfe3a PUSH 0x20000 */
        uint32_t v_ = 0x20000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe3f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe41 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe47 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe49u) return;
    }
    c->eip = 0x4cfe47u; recomp_jump(c, 0x4cfe49u); return;
}
void fn_004cfe49(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa40b1cu);  /* 004cfe49 MOV EDX,dword ptr [0xa40b1c] */
    {   /* 004cfe4f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe52 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe57 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe58 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe5au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe5au) return;
    }
    c->eip = 0x4cfe58u; recomp_jump(c, 0x4cfe5au); return;
}
void fn_004cfe5a(X86 *RECOMP_CTX c) {
    {   /* 004cfe5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cfe5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cfe5c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cfe5d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cfe5f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cfe60 RET 0x10 */
}
void fn_004cfe63(X86 *RECOMP_CTX c) {
    {   /* 004cfe63 CMP DI,0x5 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfe67u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfe67 JNE 0x4cff9e */
    c->eip = 0x4cfe67u; recomp_jump(c, 0x4cfe6du); return;
}
void fn_004cfe6d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x79a49cu);  /* 004cfe6d MOV EBX,dword ptr [0x79a49c] */
    {   /* 004cfe73 PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = shr32_f(c, c->r[7], 0x10u);  /* 004cfe79 SHR EDI,0x10 */
    {   /* 004cfe7c CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe7eu) return;
    }
    c->eip = 0x4cfe7cu; recomp_jump(c, 0x4cfe7eu); return;
}
void fn_004cfe7e(X86 *RECOMP_CTX c) {
    {   /* 004cfe7e CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfe80u; recomp_jump(c, 0x4cfe90u); return; }  /* 004cfe80 JNE 0x4cfe90 */
    c->eip = 0x4cfe80u; recomp_jump(c, 0x4cfe82u); return;
}
void fn_004cfe82(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x7d83c0u));  /* 004cfe82 MOV EDI,dword ptr [EDI*0x4 + 0x7d83c0] */
    {   /* 004cfe89 PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4cfe8eu; recomp_jump(c, 0x4cfeedu); return;  /* 004cfe8e JMP 0x4cfeed */
}
void fn_004cfe90(X86 *RECOMP_CTX c) {
    {   /* 004cfe90 PUSH 0x52a */
        uint32_t v_ = 0x52au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfe96 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfe98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfe98u) return;
    }
    c->eip = 0x4cfe96u; recomp_jump(c, 0x4cfe98u); return;
}
void fn_004cfe98(X86 *RECOMP_CTX c) {
    {   /* 004cfe98 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfe9au; recomp_jump(c, 0x4cfeaau); return; }  /* 004cfe9a JNE 0x4cfeaa */
    c->eip = 0x4cfe9au; recomp_jump(c, 0x4cfe9cu); return;
}
void fn_004cfe9c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x7d83dcu));  /* 004cfe9c MOV EDI,dword ptr [EDI*0x4 + 0x7d83dc] */
    {   /* 004cfea3 PUSH 0x672 */
        uint32_t v_ = 0x672u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4cfea8u; recomp_jump(c, 0x4cfeedu); return;  /* 004cfea8 JMP 0x4cfeed */
}
void fn_004cfeaa(X86 *RECOMP_CTX c) {
    {   /* 004cfeaa PUSH 0x52b */
        uint32_t v_ = 0x52bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeb0 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfeb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfeb2u) return;
    }
    c->eip = 0x4cfeb0u; recomp_jump(c, 0x4cfeb2u); return;
}
void fn_004cfeb2(X86 *RECOMP_CTX c) {
    {   /* 004cfeb2 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfeb4u; recomp_jump(c, 0x4cfec4u); return; }  /* 004cfeb4 JNE 0x4cfec4 */
    c->eip = 0x4cfeb4u; recomp_jump(c, 0x4cfeb6u); return;
}
void fn_004cfeb6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x7d83f8u));  /* 004cfeb6 MOV EDI,dword ptr [EDI*0x4 + 0x7d83f8] */
    {   /* 004cfebd PUSH 0x673 */
        uint32_t v_ = 0x673u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4cfec2u; recomp_jump(c, 0x4cfeedu); return;  /* 004cfec2 JMP 0x4cfeed */
}
void fn_004cfec4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xa40958u)) & 0xffu);  /* 004cfec4 MOV AL,byte ptr [0xa40958] */
    {   /* 004cfec9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfecbu; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfecb JNE 0x4cff9e */
    c->eip = 0x4cfecbu; recomp_jump(c, 0x4cfed1u); return;
}
void fn_004cfed1(X86 *RECOMP_CTX c) {
    {   /* 004cfed1 PUSH 0x50f */
        uint32_t v_ = 0x50fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfed6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfed7 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfed9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfed9u) return;
    }
    c->eip = 0x4cfed7u; recomp_jump(c, 0x4cfed9u); return;
}
void fn_004cfed9(X86 *RECOMP_CTX c) {
    {   /* 004cfed9 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cfedbu; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfedb JNE 0x4cff9e */
    c->eip = 0x4cfedbu; recomp_jump(c, 0x4cfee1u); return;
}
void fn_004cfee1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x7d8404u));  /* 004cfee1 MOV EDI,dword ptr [EDI*0x4 + 0x7d8404] */
    {   /* 004cfee8 PUSH 0x670 */
        uint32_t v_ = 0x670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeee CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfef0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfef0u) return;
    }
    c->eip = 0x4cfeeeu; recomp_jump(c, 0x4cfef0u); return;
}
void fn_004cfeed(X86 *RECOMP_CTX c) {
    {   /* 004cfeed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeee CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4cfef0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cfef0u) return;
    }
    c->eip = 0x4cfeeeu; recomp_jump(c, 0x4cfef0u); return;
}
void fn_004cfef0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004cfef0 MOV ESI,EAX */
    {   /* 004cfef2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cfef4u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cfef4 JE 0x4cff9e */
    c->eip = 0x4cfef4u; recomp_jump(c, 0x4cfefau); return;
}
void fn_004cfefa(X86 *RECOMP_CTX c) {
    {   /* 004cfefa PUSH 0x1a4 */
        uint32_t v_ = 0x1a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cfeff PUSH 0x7d84d8 */
        uint32_t v_ = 0x7d84d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff04 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 004cff06 MOV ECX,EDI */
    {   /* 004cff08 CALL 0x6f9ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4cff0du);
        recomp_call(c, 0x6f9ec0u);
        if (c->eip != 0x4cff0du) return;
    }
    c->eip = 0x4cff08u; recomp_jump(c, 0x4cff0du); return;
}
void fn_004cff0d(X86 *RECOMP_CTX c) {
    {   /* 004cff0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff10 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff15 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff16 CALL dword ptr [0x79a4a0] */
        uint32_t t_ = rd32(0x79a4a0u);
        c->r[4] -= 4; wr32(c->r[4], 0x4cff1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cff1cu) return;
    }
    c->eip = 0x4cff16u; recomp_jump(c, 0x4cff1cu); return;
}
void fn_004cff1c(X86 *RECOMP_CTX c) {
    {   /* 004cff1c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cff1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cff1e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cff1f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cff21 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cff22 RET 0x10 */
}
void fn_004cff25(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 004cff25 MOV EBX,EDI */
    {   /* 004cff27 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004cff29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0x10u);  /* 004cff2a SHR EBX,0x10 */
    {   /* 004cff2d CALL dword ptr [0x79a48c] */
        uint32_t t_ = rd32(0x79a48cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4cff33u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4cff33u) return;
    }
    c->eip = 0x4cff2du; recomp_jump(c, 0x4cff33u); return;
}
void fn_004cff33(X86 *RECOMP_CTX c) {
    {   /* 004cff33 AND EDI,0xffff */
        uint32_t r_ = (c->r[7] & 0xffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cff39 SUB EDI,0x52c */
        uint32_t a_ = c->r[7], b_ = 0x52cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cff3fu; recomp_jump(c, 0x4cff81u); return; }  /* 004cff3f JE 0x4cff81 */
    c->eip = 0x4cff3fu; recomp_jump(c, 0x4cff41u); return;
}
void fn_004cff41(X86 *RECOMP_CTX c) {
    {   /* 004cff41 DEC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4cff42u; recomp_jump(c, 0x4cff5bu); return; }  /* 004cff42 JE 0x4cff5b */
    c->eip = 0x4cff42u; recomp_jump(c, 0x4cff44u); return;
}
void fn_004cff44(X86 *RECOMP_CTX c) {
    {   /* 004cff44 SUB EDI,0x159 */
        uint32_t a_ = c->r[7], b_ = 0x159u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cff4au; recomp_jump(c, 0x4cff9eu); return; }  /* 004cff4a JNE 0x4cff9e */
    c->eip = 0x4cff4au; recomp_jump(c, 0x4cff4cu); return;
}
void fn_004cff4c(X86 *RECOMP_CTX c) {
    {   /* 004cff4c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cff4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004cff4e MOV dword ptr [EAX],0x1 */
    {   /* 004cff54 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cff55 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cff57 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cff58 RET 0x10 */
}
void fn_004cff5b(X86 *RECOMP_CTX c) {
    {   /* 004cff5b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cff5du; recomp_jump(c, 0x4cff9eu); return; }  /* 004cff5d JNE 0x4cff9e */
    c->eip = 0x4cff5du; recomp_jump(c, 0x4cff5fu); return;
}
void fn_004cff5f(X86 *RECOMP_CTX c) {
    {   /* 004cff5f CMP byte ptr [0xa40958],0x1 */
        uint32_t ad_ = 0xa40958u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cff66u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cff66 JNE 0x4cff9e */
    c->eip = 0x4cff66u; recomp_jump(c, 0x4cff68u); return;
}
void fn_004cff68(X86 *RECOMP_CTX c) {
    {   /* 004cff68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(0xa40d48u, (uint32_t)(0x6u));  /* 004cff69 MOV dword ptr [0xa40d48],0x6 */
    {   /* 004cff73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004cff74 MOV dword ptr [EAX],0x1 */
    {   /* 004cff7a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cff7b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cff7d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cff7e RET 0x10 */
}
void fn_004cff81(X86 *RECOMP_CTX c) {
    {   /* 004cff81 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cff83u; recomp_jump(c, 0x4cff9eu); return; }  /* 004cff83 JNE 0x4cff9e */
    c->eip = 0x4cff83u; recomp_jump(c, 0x4cff85u); return;
}
void fn_004cff85(X86 *RECOMP_CTX c) {
    {   /* 004cff85 CMP byte ptr [0xa40958],0x1 */
        uint32_t ad_ = 0xa40958u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4cff8cu; recomp_jump(c, 0x4cff9eu); return; }  /* 004cff8c JNE 0x4cff9e */
    c->eip = 0x4cff8cu; recomp_jump(c, 0x4cff8eu); return;
}
void fn_004cff8e(X86 *RECOMP_CTX c) {
    wr32(0xa40d48u, (uint32_t)(0x4u));  /* 004cff8e MOV dword ptr [0xa40d48],0x4 */
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004cff98 MOV dword ptr [EAX],0x1 */
    {   /* 004cff9e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cffa0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cffa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cffa2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cffa3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cffa4 RET 0x10 */
}
void fn_004cff9e(X86 *RECOMP_CTX c) {
    {   /* 004cff9e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004cffa0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cffa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cffa2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cffa3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cffa4 RET 0x10 */
}
void fn_004cffa0(X86 *RECOMP_CTX c) {
    {   /* 004cffa0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004cffa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004cffa2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004cffa3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004cffa4 RET 0x10 */
}
void fn_0053b650(X86 *RECOMP_CTX c) {
    {   /* 0053b650 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0053b651 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0053b655 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0053b656 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0053b65a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0053b65b MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0053b65f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0053b660 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0053b664 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b665 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[3];  /* 0053b666 MOV EDX,EBX */
    c->r[1] = c->r[6];  /* 0053b668 MOV ECX,ESI */
    {   /* 0053b66a CALL 0x5ffb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x53b66fu);
        recomp_call(c, 0x5ffb00u);
        if (c->eip != 0x53b66fu) return;
    }
    c->eip = 0x53b66au; recomp_jump(c, 0x53b66fu); return;
}
void fn_0053b66f(X86 *RECOMP_CTX c) {
    {   /* 0053b66f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b671u; recomp_jump(c, 0x53b760u); return; }  /* 0053b671 JNE 0x53b760 */
    c->eip = 0x53b671u; recomp_jump(c, 0x53b677u); return;
}
void fn_0053b677(X86 *RECOMP_CTX c) {
    {   /* 0053b677 CMP EBX,0x216 */
        uint32_t a_ = c->r[3], b_ = 0x216u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x53b67du; recomp_jump(c, 0x53b714u); return; }  /* 0053b67d JA 0x53b714 */
    c->eip = 0x53b67du; recomp_jump(c, 0x53b683u); return;
}
void fn_0053b683(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x53b683u; recomp_jump(c, 0x53b6feu); return; }  /* 0053b683 JE 0x53b6fe */
    c->eip = 0x53b683u; recomp_jump(c, 0x53b685u); return;
}
void fn_0053b685(X86 *RECOMP_CTX c) {
    {   /* 0053b685 CMP EBX,0xf */
        uint32_t a_ = c->r[3], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53b688u; recomp_jump(c, 0x53b6ebu); return; }  /* 0053b688 JE 0x53b6eb */
    c->eip = 0x53b688u; recomp_jump(c, 0x53b68au); return;
}
void fn_0053b68a(X86 *RECOMP_CTX c) {
    {   /* 0053b68a CMP EBX,0x111 */
        uint32_t a_ = c->r[3], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b690u; recomp_jump(c, 0x53b75eu); return; }  /* 0053b690 JNE 0x53b75e */
    c->eip = 0x53b690u; recomp_jump(c, 0x53b696u); return;
}
void fn_0053b696(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 0053b696 MOV EBX,EDI */
    {   /* 0053b698 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b69a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0x10u);  /* 0053b69b SHR EBX,0x10 */
    {   /* 0053b69e CALL dword ptr [0x79a48c] */
        uint32_t t_ = rd32(0x79a48cu);
        c->r[4] -= 4; wr32(c->r[4], 0x53b6a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x53b6a4u) return;
    }
    c->eip = 0x53b69eu; recomp_jump(c, 0x53b6a4u); return;
}
void fn_0053b6a4(X86 *RECOMP_CTX c) {
    {   /* 0053b6a4 AND EDI,0xffff */
        uint32_t r_ = (c->r[7] & 0xffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053b6aa SUB EDI,0x686 */
        uint32_t a_ = c->r[7], b_ = 0x686u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x53b6b0u; recomp_jump(c, 0x53b6d3u); return; }  /* 0053b6b0 JE 0x53b6d3 */
    c->eip = 0x53b6b0u; recomp_jump(c, 0x53b6b2u); return;
}
void fn_0053b6b2(X86 *RECOMP_CTX c) {
    {   /* 0053b6b2 SUB EDI,0x42 */
        uint32_t a_ = c->r[7], b_ = 0x42u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b6b5u; recomp_jump(c, 0x53b75eu); return; }  /* 0053b6b5 JNE 0x53b75e */
    c->eip = 0x53b6b5u; recomp_jump(c, 0x53b6bbu); return;
}
void fn_0053b6bb(X86 *RECOMP_CTX c) {
    {   /* 0053b6bb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b6bdu; recomp_jump(c, 0x53b75eu); return; }  /* 0053b6bd JNE 0x53b75e */
    c->eip = 0x53b6bdu; recomp_jump(c, 0x53b6c3u); return;
}
void fn_0053b6c3(X86 *RECOMP_CTX c) {
    {   /* 0053b6c3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b6c4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(0x1u));  /* 0053b6c5 MOV dword ptr [EAX + 0x18],0x1 */
    {   /* 0053b6cc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053b6cd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053b6cf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b6d0 RET 0x10 */
}
void fn_0053b6d3(X86 *RECOMP_CTX c) {
    {   /* 0053b6d3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b6d5u; recomp_jump(c, 0x53b75eu); return; }  /* 0053b6d5 JNE 0x53b75e */
    c->eip = 0x53b6d5u; recomp_jump(c, 0x53b6dbu); return;
}
void fn_0053b6db(X86 *RECOMP_CTX c) {
    {   /* 0053b6db POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b6dc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(0x2u));  /* 0053b6dd MOV dword ptr [EAX + 0x18],0x2 */
    {   /* 0053b6e4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053b6e5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053b6e7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b6e8 RET 0x10 */
}
void fn_0053b6eb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0053b6eb MOV ECX,ESI */
    {   /* 0053b6ed CALL 0x5e5f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x53b6f2u);
        recomp_call(c, 0x5e5f20u);
        if (c->eip != 0x53b6f2u) return;
    }
    c->eip = 0x53b6edu; recomp_jump(c, 0x53b6f2u); return;
}
void fn_0053b6f2(X86 *RECOMP_CTX c) {
    {   /* 0053b6f2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b6f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053b6f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x1u;  /* 0053b6f5 MOV EAX,0x1 */
    {   /* 0053b6fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b6fb RET 0x10 */
}
void fn_0053b6fe(X86 *RECOMP_CTX c) {
    {   /* 0053b6fe PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[7];  /* 0053b6ff MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 0053b701 MOV ECX,ESI */
    {   /* 0053b703 CALL 0x736d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x53b708u);
        recomp_call(c, 0x736d80u);
        if (c->eip != 0x53b708u) return;
    }
    c->eip = 0x53b703u; recomp_jump(c, 0x53b708u); return;
}
void fn_0053b708(X86 *RECOMP_CTX c) {
    {   /* 0053b708 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b709 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053b70a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053b70b AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053b710 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b711 RET 0x10 */
}
void fn_0053b714(X86 *RECOMP_CTX c) {
    {   /* 0053b714 CMP EBX,0x497 */
        uint32_t a_ = c->r[3], b_ = 0x497u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x53b71au; recomp_jump(c, 0x53b75eu); return; }  /* 0053b71a JNE 0x53b75e */
    c->eip = 0x53b71au; recomp_jump(c, 0x53b71cu); return;
}
void fn_0053b71c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x79a484u);  /* 0053b71c MOV EDI,dword ptr [0x79a484] */
    {   /* 0053b722 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b724 PUSH 0xf9 */
        uint32_t v_ = 0xf9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b729 PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b72e PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b733 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b734 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x53b736u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x53b736u) return;
    }
    c->eip = 0x53b734u; recomp_jump(c, 0x53b736u); return;
}
void fn_0053b736(X86 *RECOMP_CTX c) {
    {   /* 0053b736 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b73b PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b73d PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b742 PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b747 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b748 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x53b74au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x53b74au) return;
    }
    c->eip = 0x53b748u; recomp_jump(c, 0x53b74au); return;
}
void fn_0053b74a(X86 *RECOMP_CTX c) {
    {   /* 0053b74a PUSH 0x13b */
        uint32_t v_ = 0x13bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b74f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b751 PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b756 PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b75b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0053b75c CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x53b75eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x53b75eu) return;
    }
    c->eip = 0x53b75cu; recomp_jump(c, 0x53b75eu); return;
}
void fn_0053b75e(X86 *RECOMP_CTX c) {
    {   /* 0053b75e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0053b760 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b761 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053b762 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053b763 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b764 RET 0x10 */
}
void fn_0053b760(X86 *RECOMP_CTX c) {
    {   /* 0053b760 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0053b761 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0053b762 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0053b763 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0053b764 RET 0x10 */
}