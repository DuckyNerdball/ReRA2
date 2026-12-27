#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_0069a7d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0069a7d0 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0069a7d4 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069a7d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0069a7d8 MOV EBX,dword ptr [ESP + 0x48] */
    {   /* 0069a7dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 0069a7dd MOV ESI,dword ptr [ESP + 0x50] */
    {   /* 0069a7e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x58u));  /* 0069a7e2 MOV EDI,dword ptr [ESP + 0x58] */
    {   /* 0069a7e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a7e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[6];  /* 0069a7e8 MOV EDX,ESI */
    c->r[1] = c->r[3];  /* 0069a7ea MOV ECX,EBX */
    {   /* 0069a7ec CALL 0x5ffb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a7f1u);
        recomp_call(c, 0x5ffb00u);
        if (c->eip != 0x69a7f1u) return;
    }
    c->eip = 0x69a7ecu; recomp_jump(c, 0x69a7f1u); return;
}
void fn_0069a7f1(X86 *RECOMP_CTX c) {
    {   /* 0069a7f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69a7f3u; recomp_jump(c, 0x69abc3u); return; }  /* 0069a7f3 JNE 0x69abc3 */
    c->eip = 0x69a7f3u; recomp_jump(c, 0x69a7f9u); return;
}
void fn_0069a7f9(X86 *RECOMP_CTX c) {
    {   /* 0069a7f9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a7fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a7fc CALL dword ptr [0x79a48c] */
        uint32_t t_ = rd32(0x79a48cu);
        c->r[4] -= 4; wr32(c->r[4], 0x69a802u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69a802u) return;
    }
    c->eip = 0x69a7fcu; recomp_jump(c, 0x69a802u); return;
}
void fn_0069a802(X86 *RECOMP_CTX c) {
    {   /* 0069a802 CMP ESI,0x497 */
        uint32_t a_ = c->r[6], b_ = 0x497u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x69a808u; recomp_jump(c, 0x69ab5du); return; }  /* 0069a808 JA 0x69ab5d */
    c->eip = 0x69a808u; recomp_jump(c, 0x69a80eu); return;
}
void fn_0069a80e(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x69a80eu; recomp_jump(c, 0x69a87du); return; }  /* 0069a80e JE 0x69a87d */
    c->eip = 0x69a80eu; recomp_jump(c, 0x69a810u); return;
}
void fn_0069a810(X86 *RECOMP_CTX c) {
    {   /* 0069a810 SUB ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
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
    if (c->eflags_zf) { c->eip = 0x69a813u; recomp_jump(c, 0x69a847u); return; }  /* 0069a813 JE 0x69a847 */
    c->eip = 0x69a813u; recomp_jump(c, 0x69a815u); return;
}
void fn_0069a815(X86 *RECOMP_CTX c) {
    {   /* 0069a815 SUB ESI,0x10f */
        uint32_t a_ = c->r[6], b_ = 0x10fu;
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
    if (!c->eflags_zf) { c->eip = 0x69a81bu; recomp_jump(c, 0x69abc1u); return; }  /* 0069a81b JNE 0x69abc1 */
    c->eip = 0x69a81bu; recomp_jump(c, 0x69a821u); return;
}
void fn_0069a821(X86 *RECOMP_CTX c) {
    {   /* 0069a821 CMP DI,0x423 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x423u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69a826u; recomp_jump(c, 0x69abc1u); return; }  /* 0069a826 JNE 0x69abc1 */
    c->eip = 0x69a826u; recomp_jump(c, 0x69a82cu); return;
}
void fn_0069a82c(X86 *RECOMP_CTX c) {
    c->r[1] = 0xabd6a0u;  /* 0069a82c MOV ECX,0xabd6a0 */
    wr32(c->r[0], (uint32_t)(0x1u));  /* 0069a831 MOV dword ptr [EAX],0x1 */
    {   /* 0069a837 CALL 0x405fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a83cu);
        recomp_call(c, 0x405fe0u);
        if (c->eip != 0x69a83cu) return;
    }
    c->eip = 0x69a837u; recomp_jump(c, 0x69a83cu); return;
}
void fn_0069a83c(X86 *RECOMP_CTX c) {
    {   /* 0069a83c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069a83d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069a83e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069a840 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069a841 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069a844 RET 0x10 */
}
void fn_0069a847(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabd6d4u);  /* 0069a847 MOV EAX,dword ptr [0xabd6d4] */
    {   /* 0069a84c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69a84eu; recomp_jump(c, 0x69abc1u); return; }  /* 0069a84e JE 0x69abc1 */
    c->eip = 0x69a84eu; recomp_jump(c, 0x69a854u); return;
}
void fn_0069a854(X86 *RECOMP_CTX c) {
    c->r[1] = 0xabd6a0u;  /* 0069a854 MOV ECX,0xabd6a0 */
    {   /* 0069a859 CALL 0x405fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a85eu);
        recomp_call(c, 0x405fe0u);
        if (c->eip != 0x69a85eu) return;
    }
    c->eip = 0x69a859u; recomp_jump(c, 0x69a85eu); return;
}
void fn_0069a85e(X86 *RECOMP_CTX c) {
    c->r[1] = 0xabd6a0u;  /* 0069a85e MOV ECX,0xabd6a0 */
    {   /* 0069a863 CALL 0x405c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a868u);
        recomp_call(c, 0x405c10u);
        if (c->eip != 0x69a868u) return;
    }
    c->eip = 0x69a863u; recomp_jump(c, 0x69a868u); return;
}
void fn_0069a868(X86 *RECOMP_CTX c) {
    {   /* 0069a868 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069a869 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xabd6d4u, (uint32_t)(0x0u));  /* 0069a86a MOV dword ptr [0xabd6d4],0x0 */
    {   /* 0069a874 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069a876 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069a877 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069a87a RET 0x10 */
}
void fn_0069a87d(X86 *RECOMP_CTX c) {
    c->r[1] = 0xabd6a0u;  /* 0069a87d MOV ECX,0xabd6a0 */
    {   /* 0069a882 CALL 0x405bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a887u);
        recomp_call(c, 0x405bf0u);
        if (c->eip != 0x69a887u) return;
    }
    c->eip = 0x69a882u; recomp_jump(c, 0x69a887u); return;
}
void fn_0069a887(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa3d290u);  /* 0069a887 MOV EDX,dword ptr [0xa3d290] */
    wr32(0xabd6d4u, (uint32_t)(0x1u));  /* 0069a88d MOV dword ptr [0xabd6d4],0x1 */
    {   /* 0069a897 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[2] + 0x60cu));  /* 0069a899 MOV EAX,dword ptr [EDX + 0x60c] */
    {   /* 0069a89f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69a8a1u; recomp_jump(c, 0x69a8abu); return; }  /* 0069a8a1 JNE 0x69a8ab */
    c->eip = 0x69a8a1u; recomp_jump(c, 0x69a8a3u); return;
}
void fn_0069a8a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x2308u));  /* 0069a8a3 MOV ECX,dword ptr [EDX + 0x2308] */
    c->eip = 0x69a8a9u; recomp_jump(c, 0x69a8c3u); return;  /* 0069a8a9 JMP 0x69a8c3 */
}
void fn_0069a8ab(X86 *RECOMP_CTX c) {
    {   /* 0069a8ab CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69a8aeu; recomp_jump(c, 0x69a8b8u); return; }  /* 0069a8ae JNE 0x69a8b8 */
    c->eip = 0x69a8aeu; recomp_jump(c, 0x69a8b0u); return;
}
void fn_0069a8b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x230cu));  /* 0069a8b0 MOV ECX,dword ptr [EDX + 0x230c] */
    c->eip = 0x69a8b6u; recomp_jump(c, 0x69a8c3u); return;  /* 0069a8b6 JMP 0x69a8c3 */
}
void fn_0069a8b8(X86 *RECOMP_CTX c) {
    {   /* 0069a8b8 CMP EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69a8bbu; recomp_jump(c, 0x69a8c3u); return; }  /* 0069a8bb JNE 0x69a8c3 */
    c->eip = 0x69a8bbu; recomp_jump(c, 0x69a8bdu); return;
}
void fn_0069a8bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x2310u));  /* 0069a8bd MOV ECX,dword ptr [EDX + 0x2310] */
    c->r[0] = 0x88888889u;  /* 0069a8c3 MOV EAX,0x88888889 */
    {   /* 0069a8c8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a8c9 IMUL ECX */
    {   /* 0069a8cb ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a8cd MOV EAX,0x88888889 */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8d2 SAR EDX,0x5 */
    c->r[1] = c->r[2];  /* 0069a8d5 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0069a8d7 SHR ECX,0x1f */
    {   /* 0069a8da ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[2];  /* 0069a8dc MOV ESI,EDX */
    imul32(c, (uint32_t)(c->r[6]));  /* 0069a8de IMUL ESI */
    {   /* 0069a8e0 ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[6];  /* 0069a8e2 MOV EDI,ESI */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8e4 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a8e7 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a8e9 SHR EAX,0x1f */
    {   /* 0069a8ec ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a8ee MOV EAX,0x88888889 */
    c->r[1] = c->r[2];  /* 0069a8f3 MOV ECX,EDX */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a8f5 IMUL ECX */
    {   /* 0069a8f7 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8f9 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a8fc MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a8fe SHR EAX,0x1f */
    {   /* 0069a901 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 0069a903 LEA EAX,dword ptr [ECX + ECX*0x2] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a906 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a909 SHL EAX,0x2 */
    {   /* 0069a90c SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 0069a90e LEA EAX,dword ptr [EDX + EDX*0x2] */
    {   /* 0069a911 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a912 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a915 SHL EAX,0x2 */
    {   /* 0069a918 SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0069a91a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a91b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0069a91c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069a920 PUSH 0x7f62a8 */
        uint32_t v_ = 0x7f62a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a925 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a926 CALL 0x783764 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a92bu);
        recomp_call(c, 0x783764u);
        if (c->eip != 0x69a92bu) return;
    }
    c->eip = 0x69a926u; recomp_jump(c, 0x69a92bu); return;
}
void fn_0069a8c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0x88888889u;  /* 0069a8c3 MOV EAX,0x88888889 */
    {   /* 0069a8c8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a8c9 IMUL ECX */
    {   /* 0069a8cb ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a8cd MOV EAX,0x88888889 */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8d2 SAR EDX,0x5 */
    c->r[1] = c->r[2];  /* 0069a8d5 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0069a8d7 SHR ECX,0x1f */
    {   /* 0069a8da ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[2];  /* 0069a8dc MOV ESI,EDX */
    imul32(c, (uint32_t)(c->r[6]));  /* 0069a8de IMUL ESI */
    {   /* 0069a8e0 ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[6];  /* 0069a8e2 MOV EDI,ESI */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8e4 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a8e7 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a8e9 SHR EAX,0x1f */
    {   /* 0069a8ec ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a8ee MOV EAX,0x88888889 */
    c->r[1] = c->r[2];  /* 0069a8f3 MOV ECX,EDX */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a8f5 IMUL ECX */
    {   /* 0069a8f7 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a8f9 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a8fc MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a8fe SHR EAX,0x1f */
    {   /* 0069a901 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 0069a903 LEA EAX,dword ptr [ECX + ECX*0x2] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a906 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a909 SHL EAX,0x2 */
    {   /* 0069a90c SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 0069a90e LEA EAX,dword ptr [EDX + EDX*0x2] */
    {   /* 0069a911 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a912 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a915 SHL EAX,0x2 */
    {   /* 0069a918 SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0069a91a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a91b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0069a91c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069a920 PUSH 0x7f62a8 */
        uint32_t v_ = 0x7f62a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a925 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a926 CALL 0x783764 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a92bu);
        recomp_call(c, 0x783764u);
        if (c->eip != 0x69a92bu) return;
    }
    c->eip = 0x69a926u; recomp_jump(c, 0x69a92bu); return;
}
void fn_0069a92b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0x79a49cu);  /* 0069a92b MOV EBP,dword ptr [0x79a49c] */
    {   /* 0069a931 ADD ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069a934 PUSH 0x6f1 */
        uint32_t v_ = 0x6f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a939 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a93a CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69a93cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69a93cu) return;
    }
    c->eip = 0x69a93au; recomp_jump(c, 0x69a93cu); return;
}
void fn_0069a93c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0069a93c LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0069a940 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a941 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a943 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a948 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a949 CALL dword ptr [0x79a4a0] */
        uint32_t t_ = rd32(0x79a4a0u);
        c->r[4] -= 4; wr32(c->r[4], 0x69a94fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69a94fu) return;
    }
    c->eip = 0x69a949u; recomp_jump(c, 0x69a94fu); return;
}
void fn_0069a94f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa3d290u);  /* 0069a94f MOV EAX,dword ptr [0xa3d290] */
    c->r[1] = rd32((c->r[0] + 0x61cu));  /* 0069a954 MOV ECX,dword ptr [EAX + 0x61c] */
    c->r[7] = (c->r[0] + 0x614u);  /* 0069a95a LEA EDI,dword ptr [EAX + 0x614] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0069a960 MOV dword ptr [ESP + 0x60],ECX */
    {   /* 0069a964 CMP dword ptr [EDI],-0x1 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69a967u; recomp_jump(c, 0x69a97fu); return; }  /* 0069a967 JE 0x69a97f */
    c->eip = 0x69a967u; recomp_jump(c, 0x69a969u); return;
}
void fn_0069a969(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0069a969 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0069a96c CALL 0x69a430 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a971u);
        recomp_call(c, 0x69a430u);
        if (c->eip != 0x69a971u) return;
    }
    c->eip = 0x69a96cu; recomp_jump(c, 0x69a971u); return;
}
void fn_0069a971(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0069a971 MOV EDX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0069a973 MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0069a977 SUB EAX,EDX */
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
    {   /* 0069a979 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0069a97b MOV dword ptr [ESP + 0x60],ECX */
    c->r[0] = 0x88888889u;  /* 0069a97f MOV EAX,0x88888889 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a984 IMUL ECX */
    {   /* 0069a986 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a988 MOV EAX,0x88888889 */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a98d SAR EDX,0x5 */
    c->r[1] = c->r[2];  /* 0069a990 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0069a992 SHR ECX,0x1f */
    {   /* 0069a995 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 0069a997 MOV EDI,EDX */
    imul32(c, (uint32_t)(c->r[7]));  /* 0069a999 IMUL EDI */
    {   /* 0069a99b ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a99d SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a9a0 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a9a2 SHR EAX,0x1f */
    {   /* 0069a9a5 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a9a7 MOV EAX,0x88888889 */
    c->r[1] = c->r[2];  /* 0069a9ac MOV ECX,EDX */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a9ae IMUL ECX */
    {   /* 0069a9b0 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a9b2 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a9b5 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a9b7 SHR EAX,0x1f */
    {   /* 0069a9ba ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 0069a9bc LEA EAX,dword ptr [ECX + ECX*0x2] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0069a9bf MOV dword ptr [ESP + 0x60],EDX */
    c->r[2] = (c->r[0] + c->r[0] * 4u);  /* 0069a9c3 LEA EDX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = c->r[7];  /* 0069a9c6 MOV EAX,EDI */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0069a9c8 SHL EDX,0x2 */
    {   /* 0069a9cb SUB EAX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 0069a9cd MOV EDX,dword ptr [ESP + 0x60] */
    {   /* 0069a9d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 0069a9d2 LEA EAX,dword ptr [EDX + EDX*0x2] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a9d5 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a9d8 SHL EAX,0x2 */
    {   /* 0069a9db SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0069a9dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0069a9df LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069a9e3 PUSH 0x7f62a8 */
        uint32_t v_ = 0x7f62a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9e9 CALL 0x783764 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a9eeu);
        recomp_call(c, 0x783764u);
        if (c->eip != 0x69a9eeu) return;
    }
    c->eip = 0x69a9e9u; recomp_jump(c, 0x69a9eeu); return;
}
void fn_0069a97f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x88888889u;  /* 0069a97f MOV EAX,0x88888889 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a984 IMUL ECX */
    {   /* 0069a986 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a988 MOV EAX,0x88888889 */
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a98d SAR EDX,0x5 */
    c->r[1] = c->r[2];  /* 0069a990 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0069a992 SHR ECX,0x1f */
    {   /* 0069a995 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 0069a997 MOV EDI,EDX */
    imul32(c, (uint32_t)(c->r[7]));  /* 0069a999 IMUL EDI */
    {   /* 0069a99b ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a99d SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a9a0 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a9a2 SHR EAX,0x1f */
    {   /* 0069a9a5 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x88888889u;  /* 0069a9a7 MOV EAX,0x88888889 */
    c->r[1] = c->r[2];  /* 0069a9ac MOV ECX,EDX */
    imul32(c, (uint32_t)(c->r[1]));  /* 0069a9ae IMUL ECX */
    {   /* 0069a9b0 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x5u);  /* 0069a9b2 SAR EDX,0x5 */
    c->r[0] = c->r[2];  /* 0069a9b5 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0069a9b7 SHR EAX,0x1f */
    {   /* 0069a9ba ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[1] * 2u);  /* 0069a9bc LEA EAX,dword ptr [ECX + ECX*0x2] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0069a9bf MOV dword ptr [ESP + 0x60],EDX */
    c->r[2] = (c->r[0] + c->r[0] * 4u);  /* 0069a9c3 LEA EDX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = c->r[7];  /* 0069a9c6 MOV EAX,EDI */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0069a9c8 SHL EDX,0x2 */
    {   /* 0069a9cb SUB EAX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 0069a9cd MOV EDX,dword ptr [ESP + 0x60] */
    {   /* 0069a9d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 0069a9d2 LEA EAX,dword ptr [EDX + EDX*0x2] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 0069a9d5 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0069a9d8 SHL EAX,0x2 */
    {   /* 0069a9db SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0069a9dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0069a9df LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069a9e3 PUSH 0x7f62a8 */
        uint32_t v_ = 0x7f62a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9e9 CALL 0x783764 */
        c->r[4] -= 4; wr32(c->r[4], 0x69a9eeu);
        recomp_call(c, 0x783764u);
        if (c->eip != 0x69a9eeu) return;
    }
    c->eip = 0x69a9e9u; recomp_jump(c, 0x69a9eeu); return;
}
void fn_0069a9ee(X86 *RECOMP_CTX c) {
    {   /* 0069a9ee ADD ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069a9f1 PUSH 0x6f2 */
        uint32_t v_ = 0x6f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9f7 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69a9f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69a9f9u) return;
    }
    c->eip = 0x69a9f7u; recomp_jump(c, 0x69a9f9u); return;
}
void fn_0069a9f9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0069a9f9 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0069a9fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069a9fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa00 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa06 CALL dword ptr [0x79a4a0] */
        uint32_t t_ = rd32(0x79a4a0u);
        c->r[4] -= 4; wr32(c->r[4], 0x69aa0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aa0cu) return;
    }
    c->eip = 0x69aa06u; recomp_jump(c, 0x69aa0cu); return;
}
void fn_0069aa0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa3d290u);  /* 0069aa0c MOV EAX,dword ptr [0xa3d290] */
    {   /* 0069aa11 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x69aa13u; recomp_jump(c, 0x69aa23u); return; }  /* 0069aa13 JG 0x69aa23 */
    c->eip = 0x69aa13u; recomp_jump(c, 0x69aa15u); return;
}
void fn_0069aa15(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x2314u);  /* 0069aa15 LEA ECX,dword ptr [EAX + 0x2314] */
    c->r[6] = (c->r[0] + 0x2333u);  /* 0069aa1b LEA ESI,dword ptr [EAX + 0x2333] */
    c->eip = 0x69aa21u; recomp_jump(c, 0x69aa2fu); return;  /* 0069aa21 JMP 0x69aa2f */
}
void fn_0069aa23(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x2352u);  /* 0069aa23 LEA ECX,dword ptr [EAX + 0x2352] */
    c->r[6] = (c->r[0] + 0x2371u);  /* 0069aa29 LEA ESI,dword ptr [EAX + 0x2371] */
    {   /* 0069aa2f PUSH 0x89 */
        uint32_t v_ = 0x89u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa34 PUSH 0x7f62c8 */
        uint32_t v_ = 0x7f62c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa39 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aa3b CALL 0x6f9ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aa40u);
        recomp_call(c, 0x6f9ec0u);
        if (c->eip != 0x69aa40u) return;
    }
    c->eip = 0x69aa3bu; recomp_jump(c, 0x69aa40u); return;
}
void fn_0069aa2f(X86 *RECOMP_CTX c) {
    {   /* 0069aa2f PUSH 0x89 */
        uint32_t v_ = 0x89u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa34 PUSH 0x7f62c8 */
        uint32_t v_ = 0x7f62c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa39 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aa3b CALL 0x6f9ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aa40u);
        recomp_call(c, 0x6f9ec0u);
        if (c->eip != 0x69aa40u) return;
    }
    c->eip = 0x69aa3bu; recomp_jump(c, 0x69aa40u); return;
}
void fn_0069aa40(X86 *RECOMP_CTX c) {
    {   /* 0069aa40 PUSH 0x8a */
        uint32_t v_ = 0x8au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa45 PUSH 0x7f62c8 */
        uint32_t v_ = 0x7f62c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa4a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0069aa4c MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0069aa4e MOV EDI,EAX */
    {   /* 0069aa50 CALL 0x6f9ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aa55u);
        recomp_call(c, 0x6f9ec0u);
        if (c->eip != 0x69aa55u) return;
    }
    c->eip = 0x69aa50u; recomp_jump(c, 0x69aa55u); return;
}
void fn_0069aa55(X86 *RECOMP_CTX c) {
    {   /* 0069aa55 PUSH 0x6f3 */
        uint32_t v_ = 0x6f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0069aa5b MOV ESI,EAX */
    {   /* 0069aa5d CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69aa5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aa5fu) return;
    }
    c->eip = 0x69aa5du; recomp_jump(c, 0x69aa5fu); return;
}
void fn_0069aa5f(X86 *RECOMP_CTX c) {
    {   /* 0069aa5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x79a4a0u);  /* 0069aa60 MOV EDI,dword ptr [0x79a4a0] */
    {   /* 0069aa66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa68 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa6e CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x69aa70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aa70u) return;
    }
    c->eip = 0x69aa6eu; recomp_jump(c, 0x69aa70u); return;
}
void fn_0069aa70(X86 *RECOMP_CTX c) {
    {   /* 0069aa70 PUSH 0x6f4 */
        uint32_t v_ = 0x6f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa76 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69aa78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aa78u) return;
    }
    c->eip = 0x69aa76u; recomp_jump(c, 0x69aa78u); return;
}
void fn_0069aa78(X86 *RECOMP_CTX c) {
    {   /* 0069aa78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa7b PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aa81 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x69aa83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aa83u) return;
    }
    c->eip = 0x69aa81u; recomp_jump(c, 0x69aa83u); return;
}
void fn_0069aa83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa322a8u);  /* 0069aa83 MOV EAX,dword ptr [0xa322a8] */
    {   /* 0069aa88 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aa8a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0069aa8c MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0069aa90 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0069aa92 MOV dword ptr [ESP + 0x60],ECX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x69aa96u; recomp_jump(c, 0x69aaf6u); return; }  /* 0069aa96 JLE 0x69aaf6 */
    c->eip = 0x69aa96u; recomp_jump(c, 0x69aa98u); return;
}
void fn_0069aa98(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa3229cu);  /* 0069aa98 MOV EDX,dword ptr [0xa3229c] */
    c->r[7] = rd32((c->r[2] + c->r[1] * 4u));  /* 0069aa9e MOV EDI,dword ptr [EDX + ECX*0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[7] + 0x135u))) & 0xffu);  /* 0069aaa1 MOV DL,byte ptr [EDI + 0x135] */
    {   /* 0069aaa7 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69aaa9u; recomp_jump(c, 0x69aae7u); return; }  /* 0069aaa9 JE 0x69aae7 */
    c->eip = 0x69aaa9u; recomp_jump(c, 0x69aaabu); return;
}
void fn_0069aaab(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x2288u);  /* 0069aaab LEA ECX,dword ptr [EDI + 0x2288] */
    {   /* 0069aab1 CALL 0x70c510 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aab6u);
        recomp_call(c, 0x70c510u);
        if (c->eip != 0x69aab6u) return;
    }
    c->eip = 0x69aab1u; recomp_jump(c, 0x69aab6u); return;
}
void fn_0069aab6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x2a90u);  /* 0069aab6 LEA ECX,dword ptr [EDI + 0x2a90] */
    {   /* 0069aabc ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aabe CALL 0x70c510 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aac3u);
        recomp_call(c, 0x70c510u);
        if (c->eip != 0x69aac3u) return;
    }
    c->eip = 0x69aabeu; recomp_jump(c, 0x69aac3u); return;
}
void fn_0069aac3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x3298u);  /* 0069aac3 LEA ECX,dword ptr [EDI + 0x3298] */
    {   /* 0069aac9 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aacb CALL 0x70c510 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aad0u);
        recomp_call(c, 0x70c510u);
        if (c->eip != 0x69aad0u) return;
    }
    c->eip = 0x69aacbu; recomp_jump(c, 0x69aad0u); return;
}
void fn_0069aad0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x3aa0u);  /* 0069aad0 LEA ECX,dword ptr [EDI + 0x3aa0] */
    {   /* 0069aad6 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aad8 CALL 0x70c510 */
        c->r[4] -= 4; wr32(c->r[4], 0x69aaddu);
        recomp_call(c, 0x70c510u);
        if (c->eip != 0x69aaddu) return;
    }
    c->eip = 0x69aad8u; recomp_jump(c, 0x69aaddu); return;
}
void fn_0069aadd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0069aadd MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0069aae1 ADD ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 0069aae3 MOV EAX,dword ptr [ESP + 0x5c] */
    {   /* 0069aae7 INC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aae8 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0069aaea MOV dword ptr [ESP + 0x60],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x69aaeeu; recomp_jump(c, 0x69aa98u); return; }  /* 0069aaee JL 0x69aa98 */
    c->eip = 0x69aaeeu; recomp_jump(c, 0x69aaf0u); return;
}
void fn_0069aae7(X86 *RECOMP_CTX c) {
    {   /* 0069aae7 INC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069aae8 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0069aaea MOV dword ptr [ESP + 0x60],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x69aaeeu; recomp_jump(c, 0x69aa98u); return; }  /* 0069aaee JL 0x69aa98 */
    c->eip = 0x69aaeeu; recomp_jump(c, 0x69aaf0u); return;
}
void fn_0069aaf0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x79a4a0u);  /* 0069aaf0 MOV EDI,dword ptr [0x79a4a0] */
    {   /* 0069aaf6 PUSH 0x72b */
        uint32_t v_ = 0x72bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aafb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aafc CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69aafeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aafeu) return;
    }
    c->eip = 0x69aafcu; recomp_jump(c, 0x69aafeu); return;
}
void fn_0069aaf6(X86 *RECOMP_CTX c) {
    {   /* 0069aaf6 PUSH 0x72b */
        uint32_t v_ = 0x72bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aafb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aafc CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69aafeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69aafeu) return;
    }
    c->eip = 0x69aafcu; recomp_jump(c, 0x69aafeu); return;
}
void fn_0069aafe(X86 *RECOMP_CTX c) {
    {   /* 0069aafe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aaff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab01 PUSH 0x4d7 */
        uint32_t v_ = 0x4d7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab07 CALL dword ptr [0x79a470] */
        uint32_t t_ = rd32(0x79a470u);
        c->r[4] -= 4; wr32(c->r[4], 0x69ab0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69ab0du) return;
    }
    c->eip = 0x69ab07u; recomp_jump(c, 0x69ab0du); return;
}
void fn_0069ab0d(X86 *RECOMP_CTX c) {
    {   /* 0069ab0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0069ab0e LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0069ab12 PUSH 0x7d1598 */
        uint32_t v_ = 0x7d1598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab18 CALL 0x783764 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab1du);
        recomp_call(c, 0x783764u);
        if (c->eip != 0x69ab1du) return;
    }
    c->eip = 0x69ab18u; recomp_jump(c, 0x69ab1du); return;
}
void fn_0069ab1d(X86 *RECOMP_CTX c) {
    {   /* 0069ab1d ADD ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069ab20 PUSH 0x6f6 */
        uint32_t v_ = 0x6f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab26 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x69ab28u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69ab28u) return;
    }
    c->eip = 0x69ab26u; recomp_jump(c, 0x69ab28u); return;
}
void fn_0069ab28(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0069ab28 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0069ab2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab2f PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab35 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x69ab37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69ab37u) return;
    }
    c->eip = 0x69ab35u; recomp_jump(c, 0x69ab37u); return;
}
void fn_0069ab37(X86 *RECOMP_CTX c) {
    {   /* 0069ab37 PUSH 0x7e5648 */
        uint32_t v_ = 0x7e5648u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xa35d78u;  /* 0069ab3c MOV ECX,0xa35d78 */
    {   /* 0069ab41 CALL 0x6e8510 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab46u);
        recomp_call(c, 0x6e8510u);
        if (c->eip != 0x69ab46u) return;
    }
    c->eip = 0x69ab41u; recomp_jump(c, 0x69ab46u); return;
}
void fn_0069ab46(X86 *RECOMP_CTX c) {
    {   /* 0069ab46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xa35d78u;  /* 0069ab47 MOV ECX,0xa35d78 */
    {   /* 0069ab4c CALL 0x6e7eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab51u);
        recomp_call(c, 0x6e7eb0u);
        if (c->eip != 0x69ab51u) return;
    }
    c->eip = 0x69ab4cu; recomp_jump(c, 0x69ab51u); return;
}
void fn_0069ab51(X86 *RECOMP_CTX c) {
    {   /* 0069ab51 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069ab52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069ab53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069ab54 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069ab56 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069ab57 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069ab5a RET 0x10 */
}
void fn_0069ab5d(X86 *RECOMP_CTX c) {
    {   /* 0069ab5d SUB ESI,0x4d8 */
        uint32_t a_ = c->r[6], b_ = 0x4d8u;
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
    if (c->eflags_zf) { c->eip = 0x69ab63u; recomp_jump(c, 0x69aba9u); return; }  /* 0069ab63 JE 0x69aba9 */
    c->eip = 0x69ab63u; recomp_jump(c, 0x69ab65u); return;
}
void fn_0069ab65(X86 *RECOMP_CTX c) {
    {   /* 0069ab65 SUB ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    if (!c->eflags_zf) { c->eip = 0x69ab68u; recomp_jump(c, 0x69abc1u); return; }  /* 0069ab68 JNE 0x69abc1 */
    c->eip = 0x69ab68u; recomp_jump(c, 0x69ab6au); return;
}
void fn_0069ab6a(X86 *RECOMP_CTX c) {
    c->r[1] = 0xabd6a0u;  /* 0069ab6a MOV ECX,0xabd6a0 */
    {   /* 0069ab6f CALL 0x405d50 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab74u);
        recomp_call(c, 0x405d50u);
        if (c->eip != 0x69ab74u) return;
    }
    c->eip = 0x69ab6fu; recomp_jump(c, 0x69ab74u); return;
}
void fn_0069ab74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x839848u);  /* 0069ab74 MOV EAX,dword ptr [0x839848] */
    {   /* 0069ab79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = 0x2000u;  /* 0069ab7d MOV EDX,0x2000 */
    c->r[1] = rd32((c->r[0] + 0x1a8u));  /* 0069ab82 MOV ECX,dword ptr [EAX + 0x1a8] */
    {   /* 0069ab88 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ab8d CALL 0x713db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab92u);
        recomp_call(c, 0x713db0u);
        if (c->eip != 0x69ab92u) return;
    }
    c->eip = 0x69ab8du; recomp_jump(c, 0x69ab92u); return;
}
void fn_0069ab92(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0069ab92 MOV EDX,EAX */
    c->r[1] = 0xabd6a0u;  /* 0069ab94 MOV ECX,0xabd6a0 */
    {   /* 0069ab99 CALL 0x406100 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ab9eu);
        recomp_call(c, 0x406100u);
        if (c->eip != 0x69ab9eu) return;
    }
    c->eip = 0x69ab99u; recomp_jump(c, 0x69ab9eu); return;
}
void fn_0069ab9e(X86 *RECOMP_CTX c) {
    {   /* 0069ab9e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aba0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069aba2 PUSH 0x4d3 */
        uint32_t v_ = 0x4d3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69aba7u; recomp_jump(c, 0x69abb5u); return;  /* 0069aba7 JMP 0x69abb5 */
}
void fn_0069aba9(X86 *RECOMP_CTX c) {
    {   /* 0069aba9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ababu; recomp_jump(c, 0x69abc1u); return; }  /* 0069abab JNE 0x69abc1 */
    c->eip = 0x69ababu; recomp_jump(c, 0x69abadu); return;
}
void fn_0069abad(X86 *RECOMP_CTX c) {
    {   /* 0069abad PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abaf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abb0 PUSH 0x4d5 */
        uint32_t v_ = 0x4d5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abb5 PUSH 0x72b */
        uint32_t v_ = 0x72bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abba PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abbb CALL dword ptr [0x79a484] */
        uint32_t t_ = rd32(0x79a484u);
        c->r[4] -= 4; wr32(c->r[4], 0x69abc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69abc1u) return;
    }
    c->eip = 0x69abbbu; recomp_jump(c, 0x69abc1u); return;
}
void fn_0069abb5(X86 *RECOMP_CTX c) {
    {   /* 0069abb5 PUSH 0x72b */
        uint32_t v_ = 0x72bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abba PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069abbb CALL dword ptr [0x79a484] */
        uint32_t t_ = rd32(0x79a484u);
        c->r[4] -= 4; wr32(c->r[4], 0x69abc1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x69abc1u) return;
    }
    c->eip = 0x69abbbu; recomp_jump(c, 0x69abc1u); return;
}
void fn_0069abc1(X86 *RECOMP_CTX c) {
    {   /* 0069abc1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069abc3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069abc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069abc5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069abc6 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069abc9 RET 0x10 */
}
void fn_0069abc3(X86 *RECOMP_CTX c) {
    {   /* 0069abc3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069abc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069abc5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069abc6 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069abc9 RET 0x10 */
}
void fn_0070c510(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x800u));  /* 0070c510 MOV EDX,dword ptr [ECX + 0x800] */
    {   /* 0070c516 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c518 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x70c51au; recomp_jump(c, 0x70c528u); return; }  /* 0070c51a JLE 0x70c528 */
    c->eip = 0x70c51au; recomp_jump(c, 0x70c51cu); return;
}
void fn_0070c51c(X86 *RECOMP_CTX c) {
    {   /* 0070c51c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_0070c51d: ;
    c->r[6] = rd32(c->r[1]);  /* 0070c51d MOV ESI,dword ptr [ECX] */
    {   /* 0070c51f ADD ECX,0x4 */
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
    {   /* 0070c522 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c524 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0070c51d; }  /* 0070c525 JNE 0x70c51d */
    c->eip = 0x70c525u; recomp_jump(c, 0x70c527u); return;
}
void fn_0070c51d(X86 *RECOMP_CTX c) {
L_0070c51d: ;
    c->r[6] = rd32(c->r[1]);  /* 0070c51d MOV ESI,dword ptr [ECX] */
    {   /* 0070c51f ADD ECX,0x4 */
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
    {   /* 0070c522 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0070c524 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0070c51d; }  /* 0070c525 JNE 0x70c51d */
    c->eip = 0x70c525u; recomp_jump(c, 0x70c527u); return;
}
void fn_0070c527(X86 *RECOMP_CTX c) {
    {   /* 0070c527 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c528 RET */
}
void fn_0070c528(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0070c528 RET */
}