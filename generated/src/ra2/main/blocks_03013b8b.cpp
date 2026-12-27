#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_03013b8b(X86 *RECOMP_CTX c) {
    c->eip = 0x3013b8bu; recomp_jump(c, 0x3013c1du); return;  /* 03013b8b JMP 0x3013c1d */
}
void fn_03013b90(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 03013b90 MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 03013b97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffff6cu));  /* 03013b99 MOV EAX,dword ptr [EBP + -0x94] */
    {   /* 03013b9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 03013ba0 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 03013ba3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 03013ba4 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 03013ba7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 03013ba8 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 03013bab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013bac CALL 0x3014ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013bb1u);
        recomp_call(c, 0x3014ef0u);
        if (c->eip != 0x3013bb1u) return;
    }
    c->eip = 0x3013bacu; recomp_jump(c, 0x3013bb1u); return;
}
void fn_03013bb1(X86 *RECOMP_CTX c) {
    {   /* 03013bb1 ADD ESP,0x14 */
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
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 03013bb4 MOV dword ptr [EBP + -0x8],EAX */
    {   /* 03013bb7 CMP dword ptr [EBP + -0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013bbbu; recomp_jump(c, 0x3013bbfu); return; }  /* 03013bbb JNE 0x3013bbf */
    c->eip = 0x3013bbbu; recomp_jump(c, 0x3013bbdu); return;
}
void fn_03013bbd(X86 *RECOMP_CTX c) {
    c->eip = 0x3013bbdu; recomp_jump(c, 0x3013c1du); return;  /* 03013bbd JMP 0x3013c1d */
}
void fn_03013bbf(X86 *RECOMP_CTX c) {
    {   /* 03013bbf PUSH 0x63 */
        uint32_t v_ = 0x63u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013bc1 PUSH 0x302fd08 */
        uint32_t v_ = 0x302fd08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013bc6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff8u));  /* 03013bc8 MOV ECX,dword ptr [EBP + -0x8] */
    {   /* 03013bcb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013bcc CALL 0x3003d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013bd1u);
        recomp_call(c, 0x3003d60u);
        if (c->eip != 0x3013bd1u) return;
    }
    c->eip = 0x3013bccu; recomp_jump(c, 0x3013bd1u); return;
}
void fn_03013bd1(X86 *RECOMP_CTX c) {
    {   /* 03013bd1 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    c->r[2] = rd32((c->r[5] + 0xffffff70u));  /* 03013bd4 MOV EDX,dword ptr [EBP + -0x90] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 03013bda MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffff70u));  /* 03013bdc MOV EAX,dword ptr [EBP + -0x90] */
    {   /* 03013be2 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013be5u; recomp_jump(c, 0x3013be9u); return; }  /* 03013be5 JNE 0x3013be9 */
    c->eip = 0x3013be5u; recomp_jump(c, 0x3013be7u); return;
}
void fn_03013be7(X86 *RECOMP_CTX c) {
    c->eip = 0x3013be7u; recomp_jump(c, 0x3013c1du); return;  /* 03013be7 JMP 0x3013c1d */
}
void fn_03013be9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff8u));  /* 03013be9 MOV ECX,dword ptr [EBP + -0x8] */
    {   /* 03013bec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xfffffff4u));  /* 03013bed MOV EDX,dword ptr [EBP + -0xc] */
    {   /* 03013bf0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffff70u));  /* 03013bf1 MOV EAX,dword ptr [EBP + -0x90] */
    c->r[1] = rd32(c->r[0]);  /* 03013bf7 MOV ECX,dword ptr [EAX] */
    {   /* 03013bf9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013bfa CALL 0x30081b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013bffu);
        recomp_call(c, 0x30081b0u);
        if (c->eip != 0x3013bffu) return;
    }
    c->eip = 0x3013bfau; recomp_jump(c, 0x3013bffu); return;
}
void fn_03013bff(X86 *RECOMP_CTX c) {
    {   /* 03013bff ADD ESP,0xc */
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
    {   /* 03013c02 CMP dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013c06u; recomp_jump(c, 0x3013c16u); return; }  /* 03013c06 JE 0x3013c16 */
    c->eip = 0x3013c06u; recomp_jump(c, 0x3013c08u); return;
}
void fn_03013c08(X86 *RECOMP_CTX c) {
    {   /* 03013c08 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xfffffff4u));  /* 03013c0a MOV EDX,dword ptr [EBP + -0xc] */
    {   /* 03013c0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013c0e CALL 0x30047f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013c13u);
        recomp_call(c, 0x30047f0u);
        if (c->eip != 0x3013c13u) return;
    }
    c->eip = 0x3013c0eu; recomp_jump(c, 0x3013c13u); return;
}
void fn_03013c13(X86 *RECOMP_CTX c) {
    {   /* 03013c13 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    {   /* 03013c16 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013c18u; recomp_jump(c, 0x3013d56u); return;  /* 03013c18 JMP 0x3013d56 */
}
void fn_03013c16(X86 *RECOMP_CTX c) {
    {   /* 03013c16 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013c18u; recomp_jump(c, 0x3013d56u); return;  /* 03013c18 JMP 0x3013d56 */
}
void fn_03013c1d(X86 *RECOMP_CTX c) {
    {   /* 03013c1d CMP dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013c21u; recomp_jump(c, 0x3013c31u); return; }  /* 03013c21 JE 0x3013c31 */
    c->eip = 0x3013c21u; recomp_jump(c, 0x3013c23u); return;
}
void fn_03013c23(X86 *RECOMP_CTX c) {
    {   /* 03013c23 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 03013c25 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 03013c28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013c29 CALL 0x30047f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013c2eu);
        recomp_call(c, 0x30047f0u);
        if (c->eip != 0x3013c2eu) return;
    }
    c->eip = 0x3013c29u; recomp_jump(c, 0x3013c2eu); return;
}
void fn_03013c2e(X86 *RECOMP_CTX c) {
    {   /* 03013c2e ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    {   /* 03013c31 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013c34u; recomp_jump(c, 0x3013d56u); return;  /* 03013c34 JMP 0x3013d56 */
}
void fn_03013c31(X86 *RECOMP_CTX c) {
    {   /* 03013c31 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013c34u; recomp_jump(c, 0x3013d56u); return;  /* 03013c34 JMP 0x3013d56 */
}
void fn_03013c39(X86 *RECOMP_CTX c) {
    {   /* 03013c39 CMP dword ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013c3du; recomp_jump(c, 0x3013d53u); return; }  /* 03013c3d JNE 0x3013d53 */
    c->eip = 0x3013c3du; recomp_jump(c, 0x3013c43u); return;
}
void fn_03013c43(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffff5cu), (uint32_t)(0x4u));  /* 03013c43 MOV dword ptr [EBP + -0xa4],0x4 */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 03013c4d MOV ECX,dword ptr [EBP + 0x14] */
    wr32((c->r[5] + 0xffffff64u), (uint32_t)(c->r[1]));  /* 03013c50 MOV dword ptr [EBP + -0x9c],ECX */
    {   /* 03013c56 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xffffff5cu));  /* 03013c58 MOV EDX,dword ptr [EBP + -0xa4] */
    {   /* 03013c5e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013c5f PUSH 0x3033920 */
        uint32_t v_ = 0x3033920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013c64 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 03013c67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 03013c68 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 03013c6b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013c6c CALL 0x3014d50 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013c71u);
        recomp_call(c, 0x3014d50u);
        if (c->eip != 0x3013c71u) return;
    }
    c->eip = 0x3013c6cu; recomp_jump(c, 0x3013c71u); return;
}
void fn_03013c71(X86 *RECOMP_CTX c) {
    {   /* 03013c71 ADD ESP,0x14 */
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
    {   /* 03013c74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013c76u; recomp_jump(c, 0x3013c80u); return; }  /* 03013c76 JNE 0x3013c80 */
    c->eip = 0x3013c76u; recomp_jump(c, 0x3013c78u); return;
}
void fn_03013c78(X86 *RECOMP_CTX c) {
    {   /* 03013c78 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013c7bu; recomp_jump(c, 0x3013d56u); return;  /* 03013c7b JMP 0x3013d56 */
}
void fn_03013c80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffff64u));  /* 03013c80 MOV EDX,dword ptr [EBP + -0x9c] */
    wr8(c->r[2], (uint8_t)(0x0u));  /* 03013c86 MOV byte ptr [EDX],0x0 */
    wr32((c->r[5] + 0xffffff60u), (uint32_t)(0x0u));  /* 03013c89 MOV dword ptr [EBP + -0xa0],0x0 */
    c->eip = 0x3013c93u; recomp_jump(c, 0x3013ca4u); return;  /* 03013c93 JMP 0x3013ca4 */
}
void fn_03013c95(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffff60u));  /* 03013c95 MOV EAX,dword ptr [EBP + -0xa0] */
    {   /* 03013c9b ADD EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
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
    wr32((c->r[5] + 0xffffff60u), (uint32_t)(c->r[0]));  /* 03013c9e MOV dword ptr [EBP + -0xa0],EAX */
    {   /* 03013ca4 CMP dword ptr [EBP + -0xa0],0x4 */
        uint32_t ad_ = (c->r[5] + 0xffffff60u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x3013cabu; recomp_jump(c, 0x3013d4fu); return; }  /* 03013cab JGE 0x3013d4f */
    c->eip = 0x3013cabu; recomp_jump(c, 0x3013cb1u); return;
}
void fn_03013ca4(X86 *RECOMP_CTX c) {
    {   /* 03013ca4 CMP dword ptr [EBP + -0xa0],0x4 */
        uint32_t ad_ = (c->r[5] + 0xffffff60u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x3013cabu; recomp_jump(c, 0x3013d4fu); return; }  /* 03013cab JGE 0x3013d4f */
    c->eip = 0x3013cabu; recomp_jump(c, 0x3013cb1u); return;
}
void fn_03013cb1(X86 *RECOMP_CTX c) {
    {   /* 03013cb1 CMP dword ptr [0x3032324],0x1 */
        uint32_t ad_ = 0x3032324u;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x3013cb8u; recomp_jump(c, 0x3013cebu); return; }  /* 03013cb8 JLE 0x3013ceb */
    c->eip = 0x3013cb8u; recomp_jump(c, 0x3013cbau); return;
}
void fn_03013cba(X86 *RECOMP_CTX c) {
    {   /* 03013cba PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffff60u));  /* 03013cbc MOV ECX,dword ptr [EBP + -0xa0] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] * 2u + 0x3033920u))) & 0xffu);  /* 03013cc2 MOV DL,byte ptr [ECX*0x2 + 0x3033920] */
    wr8((c->r[5] + 0xffffff68u), (uint8_t)((uint8_t)c->r[2]));  /* 03013cc9 MOV byte ptr [EBP + -0x98],DL */
    c->r[0] = rd32((c->r[5] + 0xffffff68u));  /* 03013ccf MOV EAX,dword ptr [EBP + -0x98] */
    {   /* 03013cd5 AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03013cda PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013cdb CALL 0x300bdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013ce0u);
        recomp_call(c, 0x300bdf0u);
        if (c->eip != 0x3013ce0u) return;
    }
    c->eip = 0x3013cdbu; recomp_jump(c, 0x3013ce0u); return;
}
void fn_03013ce0(X86 *RECOMP_CTX c) {
    {   /* 03013ce0 ADD ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    wr32((c->r[5] + 0xffffff58u), (uint32_t)(c->r[0]));  /* 03013ce3 MOV dword ptr [EBP + -0xa8],EAX */
    c->eip = 0x3013ce9u; recomp_jump(c, 0x3013d1eu); return;  /* 03013ce9 JMP 0x3013d1e */
}
void fn_03013ceb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffff60u));  /* 03013ceb MOV ECX,dword ptr [EBP + -0xa0] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] * 2u + 0x3033920u))) & 0xffu);  /* 03013cf1 MOV DL,byte ptr [ECX*0x2 + 0x3033920] */
    wr8((c->r[5] + 0xffffff68u), (uint8_t)((uint8_t)c->r[2]));  /* 03013cf8 MOV byte ptr [EBP + -0x98],DL */
    c->r[0] = rd32((c->r[5] + 0xffffff68u));  /* 03013cfe MOV EAX,dword ptr [EBP + -0x98] */
    {   /* 03013d04 AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0x3032118u);  /* 03013d09 MOV ECX,dword ptr [0x3032118] */
    {   /* 03013d0f XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[1] + c->r[0] * 2u))) & 0xffffu);  /* 03013d11 MOV DX,word ptr [ECX + EAX*0x2] */
    {   /* 03013d15 AND EDX,0x4 */
        uint32_t r_ = (c->r[2] & 0x4u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffff58u), (uint32_t)(c->r[2]));  /* 03013d18 MOV dword ptr [EBP + -0xa8],EDX */
    {   /* 03013d1e CMP dword ptr [EBP + -0xa8],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffff58u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013d25u; recomp_jump(c, 0x3013d48u); return; }  /* 03013d25 JE 0x3013d48 */
    c->eip = 0x3013d25u; recomp_jump(c, 0x3013d27u); return;
}
void fn_03013d1e(X86 *RECOMP_CTX c) {
    {   /* 03013d1e CMP dword ptr [EBP + -0xa8],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffff58u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013d25u; recomp_jump(c, 0x3013d48u); return; }  /* 03013d25 JE 0x3013d48 */
    c->eip = 0x3013d25u; recomp_jump(c, 0x3013d27u); return;
}
void fn_03013d27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffff64u));  /* 03013d27 MOV EAX,dword ptr [EBP + -0x9c] */
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[0]));  /* 03013d2d MOVSX ECX,byte ptr [EAX] */
    c->r[1] = imul2_32_f(c, c->r[1], 0xau);  /* 03013d30 IMUL ECX,ECX,0xa */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[5] + 0xffffff68u)));  /* 03013d33 MOVSX EDX,byte ptr [EBP + -0x98] */
    c->r[0] = (c->r[1] + c->r[2] + 0xffffffd0u);  /* 03013d3a LEA EAX,dword ptr [ECX + EDX*0x1 + -0x30] */
    c->r[1] = rd32((c->r[5] + 0xffffff64u));  /* 03013d3e MOV ECX,dword ptr [EBP + -0x9c] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 03013d44 MOV byte ptr [ECX],AL */
    c->eip = 0x3013d46u; recomp_jump(c, 0x3013d4au); return;  /* 03013d46 JMP 0x3013d4a */
}
void fn_03013d48(X86 *RECOMP_CTX c) {
    c->eip = 0x3013d48u; recomp_jump(c, 0x3013d4fu); return;  /* 03013d48 JMP 0x3013d4f */
}
void fn_03013d4a(X86 *RECOMP_CTX c) {
    c->eip = 0x3013d4au; recomp_jump(c, 0x3013c95u); return;  /* 03013d4a JMP 0x3013c95 */
}
void fn_03013d4f(X86 *RECOMP_CTX c) {
    {   /* 03013d4f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013d51u; recomp_jump(c, 0x3013d56u); return;  /* 03013d51 JMP 0x3013d56 */
}
void fn_03013d53(X86 *RECOMP_CTX c) {
    {   /* 03013d53 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[5];  /* 03013d56 MOV ESP,EBP */
    {   /* 03013d58 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013d59 RET */
}
void fn_03013d56(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 03013d56 MOV ESP,EBP */
    {   /* 03013d58 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013d59 RET */
}
void fn_03013d70(X86 *RECOMP_CTX c) {
    {   /* 03013d70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 03013d71 MOV EBP,ESP */
    {   /* 03013d73 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013d75 PUSH 0x302fd18 */
        uint32_t v_ = 0x302fd18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013d7a PUSH 0x300c29c */
        uint32_t v_ = 0x300c29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 03013d7f MOV EAX,dword ptr FS:[0x0] */
    {   /* 03013d85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 03013d86 MOV dword ptr FS:[0x0],ESP */
    {   /* 03013d8d ADD ESP,-0x24 */
        uint32_t a_ = c->r[4], b_ = 0xffffffdcu;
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
    {   /* 03013d90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013d91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013d92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03013d93 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 03013d96 CMP dword ptr [0x303392c],0x0 */
        uint32_t ad_ = 0x303392cu;
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013d9du; recomp_jump(c, 0x3013deeu); return; }  /* 03013d9d JNE 0x3013dee */
    c->eip = 0x3013d9du; recomp_jump(c, 0x3013d9fu); return;
}
void fn_03013d9f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffe4u);  /* 03013d9f LEA EAX,dword ptr [EBP + -0x1c] */
    {   /* 03013da2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013da3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013da5 PUSH 0x302f46c */
        uint32_t v_ = 0x302f46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013daa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dac CALL dword ptr [0x30363d4] */
        uint32_t t_ = rd32(0x30363d4u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013db2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013db2u) return;
    }
    c->eip = 0x3013dacu; recomp_jump(c, 0x3013db2u); return;
}
void fn_03013db2(X86 *RECOMP_CTX c) {
    {   /* 03013db2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013db4u; recomp_jump(c, 0x3013dc2u); return; }  /* 03013db4 JE 0x3013dc2 */
    c->eip = 0x3013db4u; recomp_jump(c, 0x3013db6u); return;
}
void fn_03013db6(X86 *RECOMP_CTX c) {
    wr32(0x303392cu, (uint32_t)(0x1u));  /* 03013db6 MOV dword ptr [0x303392c],0x1 */
    c->eip = 0x3013dc0u; recomp_jump(c, 0x3013deeu); return;  /* 03013dc0 JMP 0x3013dee */
}
void fn_03013dc2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffe4u);  /* 03013dc2 LEA ECX,dword ptr [EBP + -0x1c] */
    {   /* 03013dc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dc6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dc8 PUSH 0x302f468 */
        uint32_t v_ = 0x302f468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dcd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dcf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013dd1 CALL dword ptr [0x30363d0] */
        uint32_t t_ = rd32(0x30363d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013dd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013dd7u) return;
    }
    c->eip = 0x3013dd1u; recomp_jump(c, 0x3013dd7u); return;
}
void fn_03013dd7(X86 *RECOMP_CTX c) {
    {   /* 03013dd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013dd9u; recomp_jump(c, 0x3013de7u); return; }  /* 03013dd9 JE 0x3013de7 */
    c->eip = 0x3013dd9u; recomp_jump(c, 0x3013ddbu); return;
}
void fn_03013ddb(X86 *RECOMP_CTX c) {
    wr32(0x303392cu, (uint32_t)(0x2u));  /* 03013ddb MOV dword ptr [0x303392c],0x2 */
    c->eip = 0x3013de5u; recomp_jump(c, 0x3013deeu); return;  /* 03013de5 JMP 0x3013dee */
}
void fn_03013de7(X86 *RECOMP_CTX c) {
    {   /* 03013de7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013de9u; recomp_jump(c, 0x3013fc9u); return;  /* 03013de9 JMP 0x3013fc9 */
}
void fn_03013dee(X86 *RECOMP_CTX c) {
    {   /* 03013dee CMP dword ptr [0x303392c],0x1 */
        uint32_t ad_ = 0x303392cu;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013df5u; recomp_jump(c, 0x3013e12u); return; }  /* 03013df5 JNE 0x3013e12 */
    c->eip = 0x3013df5u; recomp_jump(c, 0x3013df7u); return;
}
void fn_03013df7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 03013df7 MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 03013dfa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013dfb MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 03013dfe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 03013dff MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 03013e02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 03013e03 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 03013e06 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e07 CALL dword ptr [0x30363d4] */
        uint32_t t_ = rd32(0x30363d4u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013e0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013e0du) return;
    }
    c->eip = 0x3013e07u; recomp_jump(c, 0x3013e0du); return;
}
void fn_03013e0d(X86 *RECOMP_CTX c) {
    c->eip = 0x3013e0du; recomp_jump(c, 0x3013fc9u); return;  /* 03013e0d JMP 0x3013fc9 */
}
void fn_03013e12(X86 *RECOMP_CTX c) {
    {   /* 03013e12 CMP dword ptr [0x303392c],0x2 */
        uint32_t ad_ = 0x303392cu;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013e19u; recomp_jump(c, 0x3013fc7u); return; }  /* 03013e19 JNE 0x3013fc7 */
    c->eip = 0x3013e19u; recomp_jump(c, 0x3013e1fu); return;
}
void fn_03013e1f(X86 *RECOMP_CTX c) {
    {   /* 03013e1f CMP dword ptr [EBP + 0x18],0x0 */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013e23u; recomp_jump(c, 0x3013e2du); return; }  /* 03013e23 JNE 0x3013e2d */
    c->eip = 0x3013e23u; recomp_jump(c, 0x3013e25u); return;
}
void fn_03013e25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x30338a4u);  /* 03013e25 MOV EAX,dword ptr [0x30338a4] */
    wr32((c->r[5] + 0x18u), (uint32_t)(c->r[0]));  /* 03013e2a MOV dword ptr [EBP + 0x18],EAX */
    {   /* 03013e2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e31 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 03013e35 MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 03013e38 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03013e39 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03013e3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e3d PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 03013e42 MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 03013e45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e46 CALL dword ptr [0x30362e8] */
        uint32_t t_ = rd32(0x30362e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013e4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013e4cu) return;
    }
    c->eip = 0x3013e46u; recomp_jump(c, 0x3013e4cu); return;
}
void fn_03013e2d(X86 *RECOMP_CTX c) {
    {   /* 03013e2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e31 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 03013e35 MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 03013e38 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03013e39 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03013e3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e3d PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 03013e42 MOV EAX,dword ptr [EBP + 0x18] */
    {   /* 03013e45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e46 CALL dword ptr [0x30362e8] */
        uint32_t t_ = rd32(0x30362e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013e4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013e4cu) return;
    }
    c->eip = 0x3013e46u; recomp_jump(c, 0x3013e4cu); return;
}
void fn_03013e4c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[0]));  /* 03013e4c MOV dword ptr [EBP + -0x28],EAX */
    {   /* 03013e4f CMP dword ptr [EBP + -0x28],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013e53u; recomp_jump(c, 0x3013e5cu); return; }  /* 03013e53 JNE 0x3013e5c */
    c->eip = 0x3013e53u; recomp_jump(c, 0x3013e55u); return;
}
void fn_03013e55(X86 *RECOMP_CTX c) {
    {   /* 03013e55 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013e57u; recomp_jump(c, 0x3013fc9u); return;  /* 03013e57 JMP 0x3013fc9 */
}
void fn_03013e5c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 03013e5c MOV dword ptr [EBP + -0x4],0x0 */
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 03013e63 MOV EAX,dword ptr [EBP + -0x28] */
    {   /* 03013e66 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 03013e69 AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03013e6b CALL 0x300c0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013e70u);
        recomp_call(c, 0x300c0b0u);
        if (c->eip != 0x3013e70u) return;
    }
    c->eip = 0x3013e6bu; recomp_jump(c, 0x3013e70u); return;
}
void fn_03013e70(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[4]));  /* 03013e70 MOV dword ptr [EBP + -0x30],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03013e73 MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0xffffffd0u));  /* 03013e76 MOV ECX,dword ptr [EBP + -0x30] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[1]));  /* 03013e79 MOV dword ptr [EBP + -0x2c],ECX */
    c->r[2] = rd32((c->r[5] + 0xffffffd8u));  /* 03013e7c MOV EDX,dword ptr [EBP + -0x28] */
    {   /* 03013e7f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffd4u));  /* 03013e82 MOV EAX,dword ptr [EBP + -0x2c] */
    {   /* 03013e85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013e86 CALL 0x3009b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013e8bu);
        recomp_call(c, 0x3009b50u);
        if (c->eip != 0x3013e8bu) return;
    }
    c->eip = 0x3013e86u; recomp_jump(c, 0x3013e8bu); return;
}
void fn_03013e8b(X86 *RECOMP_CTX c) {
    {   /* 03013e8b ADD ESP,0xc */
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03013e8e MOV dword ptr [EBP + -0x4],0xffffffff */
    c->eip = 0x3013e95u; recomp_jump(c, 0x3013eaeu); return;  /* 03013e95 JMP 0x3013eae */
}
void fn_03013e97(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 03013e97 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013e9c RET */
}
void fn_03013e9d(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 03013e9d MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(0x0u));  /* 03013ea0 MOV dword ptr [EBP + -0x2c],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03013ea7 MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 03013eae CMP dword ptr [EBP + -0x2c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013eb2u; recomp_jump(c, 0x3013ebbu); return; }  /* 03013eb2 JNE 0x3013ebb */
    c->eip = 0x3013eb2u; recomp_jump(c, 0x3013eb4u); return;
}
void fn_03013eae(X86 *RECOMP_CTX c) {
    {   /* 03013eae CMP dword ptr [EBP + -0x2c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013eb2u; recomp_jump(c, 0x3013ebbu); return; }  /* 03013eb2 JNE 0x3013ebb */
    c->eip = 0x3013eb2u; recomp_jump(c, 0x3013eb4u); return;
}
void fn_03013eb4(X86 *RECOMP_CTX c) {
    {   /* 03013eb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013eb6u; recomp_jump(c, 0x3013fc9u); return;  /* 03013eb6 JMP 0x3013fc9 */
}
void fn_03013ebb(X86 *RECOMP_CTX c) {
    {   /* 03013ebb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013ebd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffffd8u));  /* 03013ebf MOV ECX,dword ptr [EBP + -0x28] */
    {   /* 03013ec2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xffffffd4u));  /* 03013ec3 MOV EDX,dword ptr [EBP + -0x2c] */
    {   /* 03013ec6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013ec7 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 03013eca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 03013ecb MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 03013ece PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013ecf PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 03013ed4 MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 03013ed7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013ed8 CALL dword ptr [0x30362e8] */
        uint32_t t_ = rd32(0x30362e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013edeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013edeu) return;
    }
    c->eip = 0x3013ed8u; recomp_jump(c, 0x3013edeu); return;
}
void fn_03013ede(X86 *RECOMP_CTX c) {
    {   /* 03013ede TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013ee0u; recomp_jump(c, 0x3013ee9u); return; }  /* 03013ee0 JNE 0x3013ee9 */
    c->eip = 0x3013ee0u; recomp_jump(c, 0x3013ee2u); return;
}
void fn_03013ee2(X86 *RECOMP_CTX c) {
    {   /* 03013ee2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013ee4u; recomp_jump(c, 0x3013fc9u); return;  /* 03013ee4 JMP 0x3013fc9 */
}
void fn_03013ee9(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 03013ee9 MOV dword ptr [EBP + -0x4],0x1 */
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 03013ef0 MOV EAX,dword ptr [EBP + -0x28] */
    c->r[0] = (c->r[0] + c->r[0] + 0x2u);  /* 03013ef3 LEA EAX,dword ptr [EAX + EAX*0x1 + 0x2] */
    {   /* 03013ef7 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 03013efa AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03013efc CALL 0x300c0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013f01u);
        recomp_call(c, 0x300c0b0u);
        if (c->eip != 0x3013f01u) return;
    }
    c->eip = 0x3013efcu; recomp_jump(c, 0x3013f01u); return;
}
void fn_03013f01(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(c->r[4]));  /* 03013f01 MOV dword ptr [EBP + -0x34],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03013f04 MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0xffffffccu));  /* 03013f07 MOV ECX,dword ptr [EBP + -0x34] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[1]));  /* 03013f0a MOV dword ptr [EBP + -0x24],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03013f0d MOV dword ptr [EBP + -0x4],0xffffffff */
    c->eip = 0x3013f14u; recomp_jump(c, 0x3013f2du); return;  /* 03013f14 JMP 0x3013f2d */
}
void fn_03013f16(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 03013f16 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013f1b RET */
}
void fn_03013f1c(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 03013f1c MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x0u));  /* 03013f1f MOV dword ptr [EBP + -0x24],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03013f26 MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 03013f2d CMP dword ptr [EBP + -0x24],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013f31u; recomp_jump(c, 0x3013f3au); return; }  /* 03013f31 JNE 0x3013f3a */
    c->eip = 0x3013f31u; recomp_jump(c, 0x3013f33u); return;
}
void fn_03013f2d(X86 *RECOMP_CTX c) {
    {   /* 03013f2d CMP dword ptr [EBP + -0x24],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013f31u; recomp_jump(c, 0x3013f3au); return; }  /* 03013f31 JNE 0x3013f3a */
    c->eip = 0x3013f31u; recomp_jump(c, 0x3013f33u); return;
}
void fn_03013f33(X86 *RECOMP_CTX c) {
    {   /* 03013f33 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013f35u; recomp_jump(c, 0x3013fc9u); return;  /* 03013f35 JMP 0x3013fc9 */
}
void fn_03013f3a(X86 *RECOMP_CTX c) {
    {   /* 03013f3a CMP dword ptr [EBP + 0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3013f3eu; recomp_jump(c, 0x3013f49u); return; }  /* 03013f3e JNE 0x3013f49 */
    c->eip = 0x3013f3eu; recomp_jump(c, 0x3013f40u); return;
}
void fn_03013f40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0x3033894u);  /* 03013f40 MOV EDX,dword ptr [0x3033894] */
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[2]));  /* 03013f46 MOV dword ptr [EBP + 0x1c],EDX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013f49 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f4c MOV ECX,dword ptr [EBP + -0x24] */
    wr16((c->r[1] + c->r[0] * 2u), (uint16_t)(0xffffu));  /* 03013f4f MOV word ptr [ECX + EAX*0x2],0xffff */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 03013f55 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f58 MOV EAX,dword ptr [EBP + -0x24] */
    wr16((c->r[0] + c->r[2] * 2u + 0xfffffffeu), (uint16_t)(0xffffu));  /* 03013f5b MOV word ptr [EAX + EDX*0x2 + -0x2],0xffff */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f62 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03013f65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xffffffd8u));  /* 03013f66 MOV EDX,dword ptr [EBP + -0x28] */
    {   /* 03013f69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffd4u));  /* 03013f6a MOV EAX,dword ptr [EBP + -0x2c] */
    {   /* 03013f6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 03013f6e MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 03013f71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x1cu));  /* 03013f72 MOV EDX,dword ptr [EBP + 0x1c] */
    {   /* 03013f75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013f76 CALL dword ptr [0x30363d0] */
        uint32_t t_ = rd32(0x30363d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013f7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013f7cu) return;
    }
    c->eip = 0x3013f76u; recomp_jump(c, 0x3013f7cu); return;
}
void fn_03013f49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013f49 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f4c MOV ECX,dword ptr [EBP + -0x24] */
    wr16((c->r[1] + c->r[0] * 2u), (uint16_t)(0xffffu));  /* 03013f4f MOV word ptr [ECX + EAX*0x2],0xffff */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 03013f55 MOV EDX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f58 MOV EAX,dword ptr [EBP + -0x24] */
    wr16((c->r[0] + c->r[2] * 2u + 0xfffffffeu), (uint16_t)(0xffffu));  /* 03013f5b MOV word ptr [EAX + EDX*0x2 + -0x2],0xffff */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f62 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03013f65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xffffffd8u));  /* 03013f66 MOV EDX,dword ptr [EBP + -0x28] */
    {   /* 03013f69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffd4u));  /* 03013f6a MOV EAX,dword ptr [EBP + -0x2c] */
    {   /* 03013f6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 03013f6e MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 03013f71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x1cu));  /* 03013f72 MOV EDX,dword ptr [EBP + 0x1c] */
    {   /* 03013f75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013f76 CALL dword ptr [0x30363d0] */
        uint32_t t_ = rd32(0x30363d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x3013f7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3013f7cu) return;
    }
    c->eip = 0x3013f76u; recomp_jump(c, 0x3013f7cu); return;
}
void fn_03013f7c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 03013f7c MOV dword ptr [EBP + -0x20],EAX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013f7f MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f82 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03013f85 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[1] + c->r[0] * 2u + 0xfffffffeu))) & 0xffffu);  /* 03013f87 MOV DX,word ptr [ECX + EAX*0x2 + -0x2] */
    {   /* 03013f8c CMP EDX,0xffff */
        uint32_t a_ = c->r[2], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013f92u; recomp_jump(c, 0x3013fa8u); return; }  /* 03013f92 JE 0x3013fa8 */
    c->eip = 0x3013f92u; recomp_jump(c, 0x3013f94u); return;
}
void fn_03013f94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013f94 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013f97 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03013f9a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[1] + c->r[0] * 2u))) & 0xffffu);  /* 03013f9c MOV DX,word ptr [ECX + EAX*0x2] */
    {   /* 03013fa0 CMP EDX,0xffff */
        uint32_t a_ = c->r[2], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3013fa6u; recomp_jump(c, 0x3013facu); return; }  /* 03013fa6 JE 0x3013fac */
    c->eip = 0x3013fa6u; recomp_jump(c, 0x3013fa8u); return;
}
void fn_03013fa8(X86 *RECOMP_CTX c) {
    {   /* 03013fa8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3013faau; recomp_jump(c, 0x3013fc9u); return;  /* 03013faa JMP 0x3013fc9 */
}
void fn_03013fac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03013fac MOV EAX,dword ptr [EBP + 0x10] */
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 03013faf SHL EAX,0x1 */
    {   /* 03013fb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 03013fb2 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03013fb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 03013fb6 MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 03013fb9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03013fba CALL 0x30035c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3013fbfu);
        recomp_call(c, 0x30035c0u);
        if (c->eip != 0x3013fbfu) return;
    }
    c->eip = 0x3013fbau; recomp_jump(c, 0x3013fbfu); return;
}
void fn_03013fbf(X86 *RECOMP_CTX c) {
    {   /* 03013fbf ADD ESP,0xc */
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
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 03013fc2 MOV EAX,dword ptr [EBP + -0x20] */
    c->eip = 0x3013fc5u; recomp_jump(c, 0x3013fc9u); return;  /* 03013fc5 JMP 0x3013fc9 */
}
void fn_03013fc7(X86 *RECOMP_CTX c) {
    {   /* 03013fc7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffc0u);  /* 03013fc9 LEA ESP,dword ptr [EBP + -0x40] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03013fcc MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03013fcf MOV dword ptr FS:[0x0],ECX */
    {   /* 03013fd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 03013fd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03013fd8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03013fd9 MOV ESP,EBP */
    {   /* 03013fdb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013fdc RET */
}
void fn_03013fc9(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[5] + 0xffffffc0u);  /* 03013fc9 LEA ESP,dword ptr [EBP + -0x40] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03013fcc MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03013fcf MOV dword ptr FS:[0x0],ECX */
    {   /* 03013fd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 03013fd7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03013fd8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03013fd9 MOV ESP,EBP */
    {   /* 03013fdb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03013fdc RET */
}
void fn_03014d50(X86 *RECOMP_CTX c) {
    {   /* 03014d50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 03014d51 MOV EBP,ESP */
    {   /* 03014d53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d55 PUSH 0x302fd80 */
        uint32_t v_ = 0x302fd80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d5a PUSH 0x300c29c */
        uint32_t v_ = 0x300c29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 03014d5f MOV EAX,dword ptr FS:[0x0] */
    {   /* 03014d65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 03014d66 MOV dword ptr FS:[0x0],ESP */
    {   /* 03014d6d ADD ESP,-0x18 */
        uint32_t a_ = c->r[4], b_ = 0xffffffe8u;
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
    {   /* 03014d70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03014d73 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 03014d76 CMP dword ptr [0x30339ec],0x0 */
        uint32_t ad_ = 0x30339ecu;
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014d7du; recomp_jump(c, 0x3014dc2u); return; }  /* 03014d7d JNE 0x3014dc2 */
    c->eip = 0x3014d7du; recomp_jump(c, 0x3014d7fu); return;
}
void fn_03014d7f(X86 *RECOMP_CTX c) {
    {   /* 03014d7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d81 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d87 CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014d8du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014d8du) return;
    }
    c->eip = 0x3014d87u; recomp_jump(c, 0x3014d8du); return;
}
void fn_03014d8d(X86 *RECOMP_CTX c) {
    {   /* 03014d8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3014d8fu; recomp_jump(c, 0x3014d9du); return; }  /* 03014d8f JE 0x3014d9d */
    c->eip = 0x3014d8fu; recomp_jump(c, 0x3014d91u); return;
}
void fn_03014d91(X86 *RECOMP_CTX c) {
    wr32(0x30339ecu, (uint32_t)(0x1u));  /* 03014d91 MOV dword ptr [0x30339ec],0x1 */
    c->eip = 0x3014d9bu; recomp_jump(c, 0x3014dc2u); return;  /* 03014d9b JMP 0x3014dc2 */
}
void fn_03014d9d(X86 *RECOMP_CTX c) {
    {   /* 03014d9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014d9f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014da1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014da3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014da5 CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014dabu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014dabu) return;
    }
    c->eip = 0x3014da5u; recomp_jump(c, 0x3014dabu); return;
}
void fn_03014dab(X86 *RECOMP_CTX c) {
    {   /* 03014dab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3014dadu; recomp_jump(c, 0x3014dbbu); return; }  /* 03014dad JE 0x3014dbb */
    c->eip = 0x3014dadu; recomp_jump(c, 0x3014dafu); return;
}
void fn_03014daf(X86 *RECOMP_CTX c) {
    wr32(0x30339ecu, (uint32_t)(0x2u));  /* 03014daf MOV dword ptr [0x30339ec],0x2 */
    c->eip = 0x3014db9u; recomp_jump(c, 0x3014dc2u); return;  /* 03014db9 JMP 0x3014dc2 */
}
void fn_03014dbb(X86 *RECOMP_CTX c) {
    {   /* 03014dbb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014dbdu; recomp_jump(c, 0x3014ed1u); return;  /* 03014dbd JMP 0x3014ed1 */
}
void fn_03014dc2(X86 *RECOMP_CTX c) {
    {   /* 03014dc2 CMP dword ptr [0x30339ec],0x1 */
        uint32_t ad_ = 0x30339ecu;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014dc9u; recomp_jump(c, 0x3014de6u); return; }  /* 03014dc9 JNE 0x3014de6 */
    c->eip = 0x3014dc9u; recomp_jump(c, 0x3014dcbu); return;
}
void fn_03014dcb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 03014dcb MOV EAX,dword ptr [EBP + 0x14] */
    {   /* 03014dce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 03014dcf MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 03014dd2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014dd3 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014dd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014dd7 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014dda PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014ddb CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014de1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014de1u) return;
    }
    c->eip = 0x3014ddbu; recomp_jump(c, 0x3014de1u); return;
}
void fn_03014de1(X86 *RECOMP_CTX c) {
    c->eip = 0x3014de1u; recomp_jump(c, 0x3014ed1u); return;  /* 03014de1 JMP 0x3014ed1 */
}
void fn_03014de6(X86 *RECOMP_CTX c) {
    {   /* 03014de6 CMP dword ptr [0x30339ec],0x2 */
        uint32_t ad_ = 0x30339ecu;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014dedu; recomp_jump(c, 0x3014ecfu); return; }  /* 03014ded JNE 0x3014ecf */
    c->eip = 0x3014dedu; recomp_jump(c, 0x3014df3u); return;
}
void fn_03014df3(X86 *RECOMP_CTX c) {
    {   /* 03014df3 CMP dword ptr [EBP + 0x18],0x0 */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014df7u; recomp_jump(c, 0x3014e02u); return; }  /* 03014df7 JNE 0x3014e02 */
    c->eip = 0x3014df7u; recomp_jump(c, 0x3014df9u); return;
}
void fn_03014df9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x30338a4u);  /* 03014df9 MOV ECX,dword ptr [0x30338a4] */
    wr32((c->r[5] + 0x18u), (uint32_t)(c->r[1]));  /* 03014dff MOV dword ptr [EBP + 0x18],ECX */
    {   /* 03014e02 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014e06 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014e09 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014e0a MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014e0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e0e CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014e14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014e14u) return;
    }
    c->eip = 0x3014e0eu; recomp_jump(c, 0x3014e14u); return;
}
void fn_03014e02(X86 *RECOMP_CTX c) {
    {   /* 03014e02 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014e06 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014e09 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014e0a MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014e0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e0e CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014e14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014e14u) return;
    }
    c->eip = 0x3014e0eu; recomp_jump(c, 0x3014e14u); return;
}
void fn_03014e14(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 03014e14 MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 03014e17 CMP dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014e1bu; recomp_jump(c, 0x3014e24u); return; }  /* 03014e1b JNE 0x3014e24 */
    c->eip = 0x3014e1bu; recomp_jump(c, 0x3014e1du); return;
}
void fn_03014e1d(X86 *RECOMP_CTX c) {
    {   /* 03014e1d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014e1fu; recomp_jump(c, 0x3014ed1u); return;  /* 03014e1f JMP 0x3014ed1 */
}
void fn_03014e24(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 03014e24 MOV dword ptr [EBP + -0x4],0x0 */
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 03014e2b MOV EAX,dword ptr [EBP + -0x1c] */
    {   /* 03014e2e ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 03014e31 AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03014e33 CALL 0x300c0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3014e38u);
        recomp_call(c, 0x300c0b0u);
        if (c->eip != 0x3014e38u) return;
    }
    c->eip = 0x3014e33u; recomp_jump(c, 0x3014e38u); return;
}
void fn_03014e38(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[4]));  /* 03014e38 MOV dword ptr [EBP + -0x28],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03014e3b MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0xffffffd8u));  /* 03014e3e MOV ECX,dword ptr [EBP + -0x28] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[1]));  /* 03014e41 MOV dword ptr [EBP + -0x20],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03014e44 MOV dword ptr [EBP + -0x4],0xffffffff */
    c->eip = 0x3014e4bu; recomp_jump(c, 0x3014e64u); return;  /* 03014e4b JMP 0x3014e64 */
}
void fn_03014e4d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 03014e4d MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03014e52 RET */
}
void fn_03014e53(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 03014e53 MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(0x0u));  /* 03014e56 MOV dword ptr [EBP + -0x20],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03014e5d MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 03014e64 CMP dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014e68u; recomp_jump(c, 0x3014e6eu); return; }  /* 03014e68 JNE 0x3014e6e */
    c->eip = 0x3014e68u; recomp_jump(c, 0x3014e6au); return;
}
void fn_03014e64(X86 *RECOMP_CTX c) {
    {   /* 03014e64 CMP dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014e68u; recomp_jump(c, 0x3014e6eu); return; }  /* 03014e68 JNE 0x3014e6e */
    c->eip = 0x3014e68u; recomp_jump(c, 0x3014e6au); return;
}
void fn_03014e6a(X86 *RECOMP_CTX c) {
    {   /* 03014e6a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014e6cu; recomp_jump(c, 0x3014ed1u); return;  /* 03014e6c JMP 0x3014ed1 */
}
void fn_03014e6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe4u));  /* 03014e6e MOV EDX,dword ptr [EBP + -0x1c] */
    {   /* 03014e71 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 03014e72 MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 03014e75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 03014e76 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 03014e79 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 03014e7a MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 03014e7d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e7e CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014e84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014e84u) return;
    }
    c->eip = 0x3014e7eu; recomp_jump(c, 0x3014e84u); return;
}
void fn_03014e84(X86 *RECOMP_CTX c) {
    {   /* 03014e84 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014e86u; recomp_jump(c, 0x3014e8cu); return; }  /* 03014e86 JNE 0x3014e8c */
    c->eip = 0x3014e86u; recomp_jump(c, 0x3014e88u); return;
}
void fn_03014e88(X86 *RECOMP_CTX c) {
    {   /* 03014e88 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014e8au; recomp_jump(c, 0x3014ed1u); return;  /* 03014e8a JMP 0x3014ed1 */
}
void fn_03014e8c(X86 *RECOMP_CTX c) {
    {   /* 03014e8c CMP dword ptr [EBP + 0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014e90u; recomp_jump(c, 0x3014eadu); return; }  /* 03014e90 JNE 0x3014ead */
    c->eip = 0x3014e90u; recomp_jump(c, 0x3014e92u); return;
}
void fn_03014e92(X86 *RECOMP_CTX c) {
    {   /* 03014e92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e94 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e96 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 03014e98 MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 03014e9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014e9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 03014e9e MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 03014ea1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014ea2 CALL dword ptr [0x3036388] */
        uint32_t t_ = rd32(0x3036388u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014ea8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014ea8u) return;
    }
    c->eip = 0x3014ea2u; recomp_jump(c, 0x3014ea8u); return;
}
void fn_03014ea8(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 03014ea8 MOV dword ptr [EBP + -0x24],EAX */
    c->eip = 0x3014eabu; recomp_jump(c, 0x3014ecau); return;  /* 03014eab JMP 0x3014eca */
}
void fn_03014ead(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 03014ead MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 03014eb0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 03014eb1 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 03014eb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014eb5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffffe0u));  /* 03014eb7 MOV ECX,dword ptr [EBP + -0x20] */
    {   /* 03014eba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014ebb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 03014ebd MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 03014ec0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014ec1 CALL dword ptr [0x3036388] */
        uint32_t t_ = rd32(0x3036388u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014ec7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014ec7u) return;
    }
    c->eip = 0x3014ec1u; recomp_jump(c, 0x3014ec7u); return;
}
void fn_03014ec7(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 03014ec7 MOV dword ptr [EBP + -0x24],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 03014eca MOV EAX,dword ptr [EBP + -0x24] */
    c->eip = 0x3014ecdu; recomp_jump(c, 0x3014ed1u); return;  /* 03014ecd JMP 0x3014ed1 */
}
void fn_03014eca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 03014eca MOV EAX,dword ptr [EBP + -0x24] */
    c->eip = 0x3014ecdu; recomp_jump(c, 0x3014ed1u); return;  /* 03014ecd JMP 0x3014ed1 */
}
void fn_03014ecf(X86 *RECOMP_CTX c) {
    {   /* 03014ecf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffccu);  /* 03014ed1 LEA ESP,dword ptr [EBP + -0x34] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03014ed4 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03014ed7 MOV dword ptr FS:[0x0],ECX */
    {   /* 03014ede POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 03014edf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03014ee0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03014ee1 MOV ESP,EBP */
    {   /* 03014ee3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03014ee4 RET */
}
void fn_03014ed1(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[5] + 0xffffffccu);  /* 03014ed1 LEA ESP,dword ptr [EBP + -0x34] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03014ed4 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03014ed7 MOV dword ptr FS:[0x0],ECX */
    {   /* 03014ede POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 03014edf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03014ee0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03014ee1 MOV ESP,EBP */
    {   /* 03014ee3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03014ee4 RET */
}
void fn_03014ef0(X86 *RECOMP_CTX c) {
    {   /* 03014ef0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 03014ef1 MOV EBP,ESP */
    {   /* 03014ef3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014ef5 PUSH 0x302fd90 */
        uint32_t v_ = 0x302fd90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014efa PUSH 0x300c29c */
        uint32_t v_ = 0x300c29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 03014eff MOV EAX,dword ptr FS:[0x0] */
    {   /* 03014f05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 03014f06 MOV dword ptr FS:[0x0],ESP */
    {   /* 03014f0d ADD ESP,-0x18 */
        uint32_t a_ = c->r[4], b_ = 0xffffffe8u;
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
    {   /* 03014f10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f12 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03014f13 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 03014f16 CMP dword ptr [0x30339f0],0x0 */
        uint32_t ad_ = 0x30339f0u;
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014f1du; recomp_jump(c, 0x3014f62u); return; }  /* 03014f1d JNE 0x3014f62 */
    c->eip = 0x3014f1du; recomp_jump(c, 0x3014f1fu); return;
}
void fn_03014f1f(X86 *RECOMP_CTX c) {
    {   /* 03014f1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f23 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f25 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f27 CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014f2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014f2du) return;
    }
    c->eip = 0x3014f27u; recomp_jump(c, 0x3014f2du); return;
}
void fn_03014f2d(X86 *RECOMP_CTX c) {
    {   /* 03014f2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3014f2fu; recomp_jump(c, 0x3014f3du); return; }  /* 03014f2f JE 0x3014f3d */
    c->eip = 0x3014f2fu; recomp_jump(c, 0x3014f31u); return;
}
void fn_03014f31(X86 *RECOMP_CTX c) {
    wr32(0x30339f0u, (uint32_t)(0x1u));  /* 03014f31 MOV dword ptr [0x30339f0],0x1 */
    c->eip = 0x3014f3bu; recomp_jump(c, 0x3014f62u); return;  /* 03014f3b JMP 0x3014f62 */
}
void fn_03014f3d(X86 *RECOMP_CTX c) {
    {   /* 03014f3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f45 CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014f4bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014f4bu) return;
    }
    c->eip = 0x3014f45u; recomp_jump(c, 0x3014f4bu); return;
}
void fn_03014f4b(X86 *RECOMP_CTX c) {
    {   /* 03014f4b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x3014f4du; recomp_jump(c, 0x3014f5bu); return; }  /* 03014f4d JE 0x3014f5b */
    c->eip = 0x3014f4du; recomp_jump(c, 0x3014f4fu); return;
}
void fn_03014f4f(X86 *RECOMP_CTX c) {
    wr32(0x30339f0u, (uint32_t)(0x2u));  /* 03014f4f MOV dword ptr [0x30339f0],0x2 */
    c->eip = 0x3014f59u; recomp_jump(c, 0x3014f62u); return;  /* 03014f59 JMP 0x3014f62 */
}
void fn_03014f5b(X86 *RECOMP_CTX c) {
    {   /* 03014f5b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014f5du; recomp_jump(c, 0x3015081u); return;  /* 03014f5d JMP 0x3015081 */
}
void fn_03014f62(X86 *RECOMP_CTX c) {
    {   /* 03014f62 CMP dword ptr [0x30339f0],0x2 */
        uint32_t ad_ = 0x30339f0u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014f69u; recomp_jump(c, 0x3014f86u); return; }  /* 03014f69 JNE 0x3014f86 */
    c->eip = 0x3014f69u; recomp_jump(c, 0x3014f6bu); return;
}
void fn_03014f6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 03014f6b MOV EAX,dword ptr [EBP + 0x14] */
    {   /* 03014f6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 03014f6f MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 03014f72 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014f73 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014f76 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014f77 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014f7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014f7b CALL dword ptr [0x30363f8] */
        uint32_t t_ = rd32(0x30363f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014f81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014f81u) return;
    }
    c->eip = 0x3014f7bu; recomp_jump(c, 0x3014f81u); return;
}
void fn_03014f81(X86 *RECOMP_CTX c) {
    c->eip = 0x3014f81u; recomp_jump(c, 0x3015081u); return;  /* 03014f81 JMP 0x3015081 */
}
void fn_03014f86(X86 *RECOMP_CTX c) {
    {   /* 03014f86 CMP dword ptr [0x30339f0],0x1 */
        uint32_t ad_ = 0x30339f0u;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014f8du; recomp_jump(c, 0x301507fu); return; }  /* 03014f8d JNE 0x301507f */
    c->eip = 0x3014f8du; recomp_jump(c, 0x3014f93u); return;
}
void fn_03014f93(X86 *RECOMP_CTX c) {
    {   /* 03014f93 CMP dword ptr [EBP + 0x18],0x0 */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014f97u; recomp_jump(c, 0x3014fa2u); return; }  /* 03014f97 JNE 0x3014fa2 */
    c->eip = 0x3014f97u; recomp_jump(c, 0x3014f99u); return;
}
void fn_03014f99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x30338a4u);  /* 03014f99 MOV ECX,dword ptr [0x30338a4] */
    wr32((c->r[5] + 0x18u), (uint32_t)(c->r[1]));  /* 03014f9f MOV dword ptr [EBP + 0x18],ECX */
    {   /* 03014fa2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014fa4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014fa6 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014fa9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014faa MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014fad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014fae CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014fb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014fb4u) return;
    }
    c->eip = 0x3014faeu; recomp_jump(c, 0x3014fb4u); return;
}
void fn_03014fa2(X86 *RECOMP_CTX c) {
    {   /* 03014fa2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014fa4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03014fa6 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03014fa9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03014faa MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03014fad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03014fae CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3014fb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3014fb4u) return;
    }
    c->eip = 0x3014faeu; recomp_jump(c, 0x3014fb4u); return;
}
void fn_03014fb4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 03014fb4 MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 03014fb7 CMP dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3014fbbu; recomp_jump(c, 0x3014fc4u); return; }  /* 03014fbb JNE 0x3014fc4 */
    c->eip = 0x3014fbbu; recomp_jump(c, 0x3014fbdu); return;
}
void fn_03014fbd(X86 *RECOMP_CTX c) {
    {   /* 03014fbd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3014fbfu; recomp_jump(c, 0x3015081u); return;  /* 03014fbf JMP 0x3015081 */
}
void fn_03014fc4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 03014fc4 MOV dword ptr [EBP + -0x4],0x0 */
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 03014fcb MOV EAX,dword ptr [EBP + -0x1c] */
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 03014fce SHL EAX,0x1 */
    {   /* 03014fd0 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 03014fd3 AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03014fd5 CALL 0x300c0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3014fdau);
        recomp_call(c, 0x300c0b0u);
        if (c->eip != 0x3014fdau) return;
    }
    c->eip = 0x3014fd5u; recomp_jump(c, 0x3014fdau); return;
}
void fn_03014fda(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[4]));  /* 03014fda MOV dword ptr [EBP + -0x28],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 03014fdd MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0xffffffd8u));  /* 03014fe0 MOV ECX,dword ptr [EBP + -0x28] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[1]));  /* 03014fe3 MOV dword ptr [EBP + -0x20],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03014fe6 MOV dword ptr [EBP + -0x4],0xffffffff */
    c->eip = 0x3014fedu; recomp_jump(c, 0x3015006u); return;  /* 03014fed JMP 0x3015006 */
}
void fn_03014fef(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 03014fef MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03014ff4 RET */
}
void fn_03014ff5(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 03014ff5 MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(0x0u));  /* 03014ff8 MOV dword ptr [EBP + -0x20],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03014fff MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 03015006 CMP dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x301500au; recomp_jump(c, 0x3015010u); return; }  /* 0301500a JNE 0x3015010 */
    c->eip = 0x301500au; recomp_jump(c, 0x301500cu); return;
}
void fn_03015006(X86 *RECOMP_CTX c) {
    {   /* 03015006 CMP dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x301500au; recomp_jump(c, 0x3015010u); return; }  /* 0301500a JNE 0x3015010 */
    c->eip = 0x301500au; recomp_jump(c, 0x301500cu); return;
}
void fn_0301500c(X86 *RECOMP_CTX c) {
    {   /* 0301500c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x301500eu; recomp_jump(c, 0x3015081u); return;  /* 0301500e JMP 0x3015081 */
}
void fn_03015010(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe4u));  /* 03015010 MOV EDX,dword ptr [EBP + -0x1c] */
    {   /* 03015013 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 03015014 MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 03015017 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 03015018 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0301501b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0301501c MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0301501f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015020 CALL dword ptr [0x3036408] */
        uint32_t t_ = rd32(0x3036408u);
        c->r[4] -= 4; wr32(c->r[4], 0x3015026u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3015026u) return;
    }
    c->eip = 0x3015020u; recomp_jump(c, 0x3015026u); return;
}
void fn_03015026(X86 *RECOMP_CTX c) {
    {   /* 03015026 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3015028u; recomp_jump(c, 0x301502eu); return; }  /* 03015028 JNE 0x301502e */
    c->eip = 0x3015028u; recomp_jump(c, 0x301502au); return;
}
void fn_0301502a(X86 *RECOMP_CTX c) {
    {   /* 0301502a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x301502cu; recomp_jump(c, 0x3015081u); return;  /* 0301502c JMP 0x3015081 */
}
void fn_0301502e(X86 *RECOMP_CTX c) {
    {   /* 0301502e CMP dword ptr [EBP + 0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3015032u; recomp_jump(c, 0x3015056u); return; }  /* 03015032 JNE 0x3015056 */
    c->eip = 0x3015032u; recomp_jump(c, 0x3015034u); return;
}
void fn_03015034(X86 *RECOMP_CTX c) {
    {   /* 03015034 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015036 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015038 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301503a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301503c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 0301503e MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 03015041 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015042 PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 03015047 MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 0301504a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301504b CALL dword ptr [0x30362e8] */
        uint32_t t_ = rd32(0x30362e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3015051u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3015051u) return;
    }
    c->eip = 0x301504bu; recomp_jump(c, 0x3015051u); return;
}
void fn_03015051(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 03015051 MOV dword ptr [EBP + -0x24],EAX */
    c->eip = 0x3015054u; recomp_jump(c, 0x301507au); return;  /* 03015054 JMP 0x301507a */
}
void fn_03015056(X86 *RECOMP_CTX c) {
    {   /* 03015056 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015058 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 0301505a MOV EDX,dword ptr [EBP + 0x14] */
    {   /* 0301505d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0301505e MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 03015061 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015062 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffffe0u));  /* 03015064 MOV ECX,dword ptr [EBP + -0x20] */
    {   /* 03015067 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015068 PUSH 0x220 */
        uint32_t v_ = 0x220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 0301506d MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 03015070 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015071 CALL dword ptr [0x30362e8] */
        uint32_t t_ = rd32(0x30362e8u);
        c->r[4] -= 4; wr32(c->r[4], 0x3015077u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3015077u) return;
    }
    c->eip = 0x3015071u; recomp_jump(c, 0x3015077u); return;
}
void fn_03015077(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 03015077 MOV dword ptr [EBP + -0x24],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 0301507a MOV EAX,dword ptr [EBP + -0x24] */
    c->eip = 0x301507du; recomp_jump(c, 0x3015081u); return;  /* 0301507d JMP 0x3015081 */
}
void fn_0301507a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 0301507a MOV EAX,dword ptr [EBP + -0x24] */
    c->eip = 0x301507du; recomp_jump(c, 0x3015081u); return;  /* 0301507d JMP 0x3015081 */
}
void fn_0301507f(X86 *RECOMP_CTX c) {
    {   /* 0301507f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffccu);  /* 03015081 LEA ESP,dword ptr [EBP + -0x34] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03015084 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03015087 MOV dword ptr FS:[0x0],ECX */
    {   /* 0301508e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0301508f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03015090 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03015091 MOV ESP,EBP */
    {   /* 03015093 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03015094 RET */
}
void fn_03015081(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[5] + 0xffffffccu);  /* 03015081 LEA ESP,dword ptr [EBP + -0x34] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 03015084 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 03015087 MOV dword ptr FS:[0x0],ECX */
    {   /* 0301508e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0301508f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 03015090 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 03015091 MOV ESP,EBP */
    {   /* 03015093 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03015094 RET */
}
void fn_0301579f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0301579f MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 030157a4 RET */
}
void fn_030157a5(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 030157a5 MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x0u));  /* 030157a8 MOV dword ptr [EBP + -0x24],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 030157af MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 030157b6 CMP dword ptr [EBP + -0x24],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x30157bau; recomp_jump(c, 0x30157c3u); return; }  /* 030157ba JNE 0x30157c3 */
    c->eip = 0x30157bau; recomp_jump(c, 0x30157bcu); return;
}
void fn_030157bc(X86 *RECOMP_CTX c) {
    {   /* 030157bc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x30157beu; recomp_jump(c, 0x30158a4u); return;  /* 030157be JMP 0x30158a4 */
}
void fn_030157c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe4u));  /* 030157c3 MOV EDX,dword ptr [EBP + -0x1c] */
    {   /* 030157c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 030157c7 MOV EAX,dword ptr [EBP + -0x24] */
    {   /* 030157ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 030157cb MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 030157ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 030157cf MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 030157d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 030157d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 030157d5 MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 030157d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 030157d9 CALL dword ptr [0x3036388] */
        uint32_t t_ = rd32(0x3036388u);
        c->r[4] -= 4; wr32(c->r[4], 0x30157dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x30157dfu) return;
    }
    c->eip = 0x30157d9u; recomp_jump(c, 0x30157dfu); return;
}
void fn_030157df(X86 *RECOMP_CTX c) {
    {   /* 030157df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x30157e1u; recomp_jump(c, 0x30157eau); return; }  /* 030157e1 JNE 0x30157ea */
    c->eip = 0x30157e1u; recomp_jump(c, 0x30157e3u); return;
}
void fn_030157e3(X86 *RECOMP_CTX c) {
    {   /* 030157e3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x30157e5u; recomp_jump(c, 0x30158a4u); return;  /* 030157e5 JMP 0x30158a4 */
}
void fn_030157ea(X86 *RECOMP_CTX c) {
    {   /* 030157ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 030157ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 030157ee MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 030157f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 030157f2 MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 030157f5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 030157f6 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 030157f8 MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 030157fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 030157fc CALL dword ptr [0x3036388] */
        uint32_t t_ = rd32(0x3036388u);
        c->r[4] -= 4; wr32(c->r[4], 0x3015802u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x3015802u) return;
    }
    c->eip = 0x30157fcu; recomp_jump(c, 0x3015802u); return;
}
void fn_03015802(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 03015802 MOV dword ptr [EBP + -0x20],EAX */
    {   /* 03015805 CMP dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3015809u; recomp_jump(c, 0x3015812u); return; }  /* 03015809 JNE 0x3015812 */
    c->eip = 0x3015809u; recomp_jump(c, 0x301580bu); return;
}
void fn_0301580b(X86 *RECOMP_CTX c) {
    {   /* 0301580b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x301580du; recomp_jump(c, 0x30158a4u); return;  /* 0301580d JMP 0x30158a4 */
}
void fn_03015812(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 03015812 MOV dword ptr [EBP + -0x4],0x1 */
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 03015819 MOV EAX,dword ptr [EBP + -0x20] */
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 0301581c SHL EAX,0x1 */
    {   /* 0301581e ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 03015821 AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 03015823 CALL 0x300c0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x3015828u);
        recomp_call(c, 0x300c0b0u);
        if (c->eip != 0x3015828u) return;
    }
    c->eip = 0x3015823u; recomp_jump(c, 0x3015828u); return;
}
void fn_03015828(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffb8u), (uint32_t)(c->r[4]));  /* 03015828 MOV dword ptr [EBP + -0x48],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 0301582b MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0xffffffb8u));  /* 0301582e MOV ECX,dword ptr [EBP + -0x48] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[1]));  /* 03015831 MOV dword ptr [EBP + -0x28],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 03015834 MOV dword ptr [EBP + -0x4],0xffffffff */
    c->eip = 0x301583bu; recomp_jump(c, 0x3015854u); return;  /* 0301583b JMP 0x3015854 */
}
void fn_0301583d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0301583d MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 03015842 RET */
}
void fn_03015843(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 03015843 MOV ESP,dword ptr [EBP + -0x18] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(0x0u));  /* 03015846 MOV dword ptr [EBP + -0x28],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0xffffffffu));  /* 0301584d MOV dword ptr [EBP + -0x4],0xffffffff */
    {   /* 03015854 CMP dword ptr [EBP + -0x28],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3015858u; recomp_jump(c, 0x301585eu); return; }  /* 03015858 JNE 0x301585e */
    c->eip = 0x3015858u; recomp_jump(c, 0x301585au); return;
}
void fn_03015854(X86 *RECOMP_CTX c) {
    {   /* 03015854 CMP dword ptr [EBP + -0x28],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x3015858u; recomp_jump(c, 0x301585eu); return; }  /* 03015858 JNE 0x301585e */
    c->eip = 0x3015858u; recomp_jump(c, 0x301585au); return;
}
void fn_0301585a(X86 *RECOMP_CTX c) {
    {   /* 0301585a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x301585cu; recomp_jump(c, 0x30158a4u); return;  /* 0301585c JMP 0x30158a4 */
}
void fn_0301585e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe0u));  /* 0301585e MOV EDX,dword ptr [EBP + -0x20] */
    {   /* 03015861 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 03015862 MOV EAX,dword ptr [EBP + -0x28] */
    {   /* 03015865 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 03015866 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 03015869 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 0301586a MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 0301586d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301586e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 03015870 MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 03015873 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 03015874 CALL dword ptr [0x3036388] */
        uint32_t t_ = rd32(0x3036388u);
        c->r[4] -= 4; wr32(c->r[4], 0x301587au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x301587au) return;
    }
    c->eip = 0x3015874u; recomp_jump(c, 0x301587au); return;
}
void fn_0301587a(X86 *RECOMP_CTX c) {
    {   /* 0301587a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x301587cu; recomp_jump(c, 0x3015882u); return; }  /* 0301587c JNE 0x3015882 */
    c->eip = 0x301587cu; recomp_jump(c, 0x301587eu); return;
}
void fn_0301587e(X86 *RECOMP_CTX c) {
    {   /* 0301587e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x3015880u; recomp_jump(c, 0x30158a4u); return;  /* 03015880 JMP 0x30158a4 */
}
void fn_03015882(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffe0u));  /* 03015882 MOV ECX,dword ptr [EBP + -0x20] */
    {   /* 03015885 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xffffffd8u));  /* 03015886 MOV EDX,dword ptr [EBP + -0x28] */
    {   /* 03015889 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 0301588a MOV EAX,dword ptr [EBP + -0x1c] */
    {   /* 0301588d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0301588e MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 03015891 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 03015892 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 03015895 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 03015896 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 03015899 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301589a CALL dword ptr [0x3036300] */
        uint32_t t_ = rd32(0x3036300u);
        c->r[4] -= 4; wr32(c->r[4], 0x30158a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x30158a0u) return;
    }
    c->eip = 0x301589au; recomp_jump(c, 0x30158a0u); return;
}
void fn_030158a0(X86 *RECOMP_CTX c) {
    c->eip = 0x30158a0u; recomp_jump(c, 0x30158a4u); return;  /* 030158a0 JMP 0x30158a4 */
}
void fn_030158a4(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[5] + 0xffffffacu);  /* 030158a4 LEA ESP,dword ptr [EBP + -0x54] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 030158a7 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 030158aa MOV dword ptr FS:[0x0],ECX */
    {   /* 030158b1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 030158b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 030158b3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 030158b4 MOV ESP,EBP */
    {   /* 030158b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 030158b7 RET */
}
void fn_0301beb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 0301beb0 MOV EAX,dword ptr [EBP + -0x1c] */
    {   /* 0301beb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0301beb4 CALL 0x30028b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x301beb9u);
        recomp_call(c, 0x30028b0u);
        if (c->eip != 0x301beb9u) return;
    }
    c->eip = 0x301beb4u; recomp_jump(c, 0x301beb9u); return;
}
void fn_0301beb9(X86 *RECOMP_CTX c) {
    {   /* 0301beb9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0301beba RET */
}