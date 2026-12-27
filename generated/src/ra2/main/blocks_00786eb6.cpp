#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_00786eb6(X86 *RECOMP_CTX c) {
    {   /* 00786eb6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00786eb7 MOV EBP,ESP */
    {   /* 00786eb9 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 00786ebc LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 00786ebf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786ec0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00786ec1 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00786ec4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00786ec5 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00786ec8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786ec9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 00786eca FLD double ptr [EAX] */
    {   /* 00786ecc FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00786ecf CALL 0x7904d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x786ed4u);
        recomp_call(c, 0x7904d0u);
        if (c->eip != 0x786ed4u) return;
    }
    c->eip = 0x786ecfu; recomp_jump(c, 0x786ed4u); return;
}
void fn_00786ed4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 00786ed4 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00786ed7 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00786eda PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 00786edb MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = (c->r[6] + 0x1u);  /* 00786ede LEA EAX,dword ptr [ESI + 0x1] */
    {   /* 00786ee1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786ee2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786ee4 CMP dword ptr [EBP + -0x10],0x2d */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00786ee8 SETE AL */
    {   /* 00786eeb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786eed TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 00786eef SETG CL */
    {   /* 00786ef2 ADD EDX,EAX */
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
    {   /* 00786ef4 ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 00786ef6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786ef7 CALL 0x790459 */
        c->r[4] -= 4; wr32(c->r[4], 0x786efcu);
        recomp_call(c, 0x790459u);
        if (c->eip != 0x786efcu) return;
    }
    c->eip = 0x786ef7u; recomp_jump(c, 0x786efcu); return;
}
void fn_00786efc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00786efc LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00786eff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f02 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f06 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f09 CALL 0x786f17 */
        c->r[4] -= 4; wr32(c->r[4], 0x786f0eu);
        recomp_call(c, 0x786f17u);
        if (c->eip != 0x786f0eu) return;
    }
    c->eip = 0x786f09u; recomp_jump(c, 0x786f0eu); return;
}
void fn_00786f0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00786f0e MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00786f11 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 00786f14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00786f15 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00786f16 RET */
}
void fn_00786f17(X86 *RECOMP_CTX c) {
    {   /* 00786f17 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00786f18 MOV EBP,ESP */
    {   /* 00786f1a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f1b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f1d CMP byte ptr [EBP + 0x18],BL */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 00786f21 MOV ESI,dword ptr [EBP + 0x14] */
    {   /* 00786f24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 00786f25 MOV EDI,dword ptr [EBP + 0x8] */
    if (c->eflags_zf) { c->eip = 0x786f28u; recomp_jump(c, 0x786f45u); return; }  /* 00786f28 JE 0x786f45 */
    c->eip = 0x786f28u; recomp_jump(c, 0x786f2au); return;
}
void fn_00786f2a(X86 *RECOMP_CTX c) {
    {   /* 00786f2a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f2c CMP dword ptr [EBP + 0xc],EBX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 00786f2f SETG AL */
    {   /* 00786f32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f33 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f35 CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00786f38 SETE AL */
    {   /* 00786f3b ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 00786f3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f3e CALL 0x7871b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x786f43u);
        recomp_call(c, 0x7871b9u);
        if (c->eip != 0x786f43u) return;
    }
    c->eip = 0x786f3eu; recomp_jump(c, 0x786f43u); return;
}
void fn_00786f43(X86 *RECOMP_CTX c) {
    {   /* 00786f43 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00786f44 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00786f45 CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 00786f48 MOV EAX,EDI */
    if (!c->eflags_zf) { c->eip = 0x786f4au; recomp_jump(c, 0x786f52u); return; }  /* 00786f4a JNE 0x786f52 */
    c->eip = 0x786f4au; recomp_jump(c, 0x786f4cu); return;
}
void fn_00786f45(X86 *RECOMP_CTX c) {
    {   /* 00786f45 CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 00786f48 MOV EAX,EDI */
    if (!c->eflags_zf) { c->eip = 0x786f4au; recomp_jump(c, 0x786f52u); return; }  /* 00786f4a JNE 0x786f52 */
    c->eip = 0x786f4au; recomp_jump(c, 0x786f4cu); return;
}
void fn_00786f4c(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)(0x2du));  /* 00786f4c MOV byte ptr [EDI],0x2d */
    c->r[0] = (c->r[7] + 0x1u);  /* 00786f4f LEA EAX,dword ptr [EDI + 0x1] */
    {   /* 00786f52 CMP dword ptr [EBP + 0xc],EBX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x786f55u; recomp_jump(c, 0x786f69u); return; }  /* 00786f55 JLE 0x786f69 */
    c->eip = 0x786f55u; recomp_jump(c, 0x786f57u); return;
}
void fn_00786f52(X86 *RECOMP_CTX c) {
    {   /* 00786f52 CMP dword ptr [EBP + 0xc],EBX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x786f55u; recomp_jump(c, 0x786f69u); return; }  /* 00786f55 JLE 0x786f69 */
    c->eip = 0x786f55u; recomp_jump(c, 0x786f57u); return;
}
void fn_00786f57(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 00786f57 MOV DL,byte ptr [EAX + 0x1] */
    c->r[1] = (c->r[0] + 0x1u);  /* 00786f5a LEA ECX,dword ptr [EAX + 0x1] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 00786f5d MOV byte ptr [EAX],DL */
    c->r[0] = c->r[1];  /* 00786f5f MOV EAX,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x82f430u)) & 0xffu);  /* 00786f61 MOV CL,byte ptr [0x82f430] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00786f67 MOV byte ptr [EAX],CL */
    {   /* 00786f69 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f6b CMP byte ptr [EBP + 0x18],BL */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f6e PUSH 0x7b17b8 */
        uint32_t v_ = 0x7b17b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00786f73 SETE CL */
    {   /* 00786f76 ADD ECX,EAX */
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
    {   /* 00786f78 ADD ECX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[5] + 0xcu));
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
    {   /* 00786f7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f7c CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x786f81u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x786f81u) return;
    }
    c->eip = 0x786f7cu; recomp_jump(c, 0x786f81u); return;
}
void fn_00786f69(X86 *RECOMP_CTX c) {
    {   /* 00786f69 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f6b CMP byte ptr [EBP + 0x18],BL */
        uint32_t ad_ = (c->r[5] + 0x18u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f6e PUSH 0x7b17b8 */
        uint32_t v_ = 0x7b17b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00786f73 SETE CL */
    {   /* 00786f76 ADD ECX,EAX */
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
    {   /* 00786f78 ADD ECX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[5] + 0xcu));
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
    {   /* 00786f7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786f7c CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x786f81u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x786f81u) return;
    }
    c->eip = 0x786f7cu; recomp_jump(c, 0x786f81u); return;
}
void fn_00786f81(X86 *RECOMP_CTX c) {
    {   /* 00786f81 CMP dword ptr [EBP + 0x10],EBX */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00786f84 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00786f85 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = c->r[0];  /* 00786f86 MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x786f88u; recomp_jump(c, 0x786f8du); return; }  /* 00786f88 JE 0x786f8d */
    c->eip = 0x786f88u; recomp_jump(c, 0x786f8au); return;
}
void fn_00786f8a(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)(0x45u));  /* 00786f8a MOV byte ptr [ECX],0x45 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00786f8d MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00786f90 INC ECX */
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
    {   /* 00786f91 CMP byte ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x786f94u; recomp_jump(c, 0x786fd2u); return; }  /* 00786f94 JE 0x786fd2 */
    c->eip = 0x786f94u; recomp_jump(c, 0x786f96u); return;
}
void fn_00786f8d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00786f8d MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00786f90 INC ECX */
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
    {   /* 00786f91 CMP byte ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x786f94u; recomp_jump(c, 0x786fd2u); return; }  /* 00786f94 JE 0x786fd2 */
    c->eip = 0x786f94u; recomp_jump(c, 0x786f96u); return;
}
void fn_00786f96(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 00786f96 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 00786f99 DEC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x786f9au; recomp_jump(c, 0x786fa1u); return; }  /* 00786f9a JNS 0x786fa1 */
    c->eip = 0x786f9au; recomp_jump(c, 0x786f9cu); return;
}
void fn_00786f9c(X86 *RECOMP_CTX c) {
    {   /* 00786f9c NEG EBX */
        uint32_t b_ = c->r[3], a_ = 0u;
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
    wr8(c->r[1], (uint8_t)(0x2du));  /* 00786f9e MOV byte ptr [ECX],0x2d */
    {   /* 00786fa1 INC ECX */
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
    {   /* 00786fa2 CMP EBX,0x64 */
        uint32_t a_ = c->r[3], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x786fa5u; recomp_jump(c, 0x786fb8u); return; }  /* 00786fa5 JL 0x786fb8 */
    c->eip = 0x786fa5u; recomp_jump(c, 0x786fa7u); return;
}
void fn_00786fa1(X86 *RECOMP_CTX c) {
    {   /* 00786fa1 INC ECX */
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
    {   /* 00786fa2 CMP EBX,0x64 */
        uint32_t a_ = c->r[3], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x786fa5u; recomp_jump(c, 0x786fb8u); return; }  /* 00786fa5 JL 0x786fb8 */
    c->eip = 0x786fa5u; recomp_jump(c, 0x786fa7u); return;
}
void fn_00786fa7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 00786fa7 MOV EAX,EBX */
    {   /* 00786fa9 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00786fab CDQ */
    {   /* 00786fac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    idiv32(c, (uint32_t)(c->r[6]), 0x786fadu);  /* 00786fad IDIV ESI */
    {   /* 00786faf ADD byte ptr [ECX],AL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 00786fb1 MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00786fb3 CDQ */
    idiv32(c, (uint32_t)(c->r[6]), 0x786fb4u);  /* 00786fb4 IDIV ESI */
    c->r[3] = c->r[2];  /* 00786fb6 MOV EBX,EDX */
    {   /* 00786fb8 INC ECX */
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
    {   /* 00786fb9 CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x786fbcu; recomp_jump(c, 0x786fcfu); return; }  /* 00786fbc JL 0x786fcf */
    c->eip = 0x786fbcu; recomp_jump(c, 0x786fbeu); return;
}
void fn_00786fb8(X86 *RECOMP_CTX c) {
    {   /* 00786fb8 INC ECX */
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
    {   /* 00786fb9 CMP EBX,0xa */
        uint32_t a_ = c->r[3], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x786fbcu; recomp_jump(c, 0x786fcfu); return; }  /* 00786fbc JL 0x786fcf */
    c->eip = 0x786fbcu; recomp_jump(c, 0x786fbeu); return;
}
void fn_00786fbe(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 00786fbe MOV EAX,EBX */
    {   /* 00786fc0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00786fc2 CDQ */
    {   /* 00786fc3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    idiv32(c, (uint32_t)(c->r[6]), 0x786fc4u);  /* 00786fc4 IDIV ESI */
    {   /* 00786fc6 ADD byte ptr [ECX],AL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 00786fc8 MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00786fca CDQ */
    idiv32(c, (uint32_t)(c->r[6]), 0x786fcbu);  /* 00786fcb IDIV ESI */
    c->r[3] = c->r[2];  /* 00786fcd MOV EBX,EDX */
    {   /* 00786fcf ADD byte ptr [ECX + 0x1],BL */
        uint32_t ad_ = (c->r[1] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 00786fd2 MOV EAX,EDI */
    {   /* 00786fd4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00786fd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00786fd6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00786fd7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00786fd8 RET */
}
void fn_00786fcf(X86 *RECOMP_CTX c) {
    {   /* 00786fcf ADD byte ptr [ECX + 0x1],BL */
        uint32_t ad_ = (c->r[1] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 00786fd2 MOV EAX,EDI */
    {   /* 00786fd4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00786fd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00786fd6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00786fd7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00786fd8 RET */
}
void fn_00786fd2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 00786fd2 MOV EAX,EDI */
    {   /* 00786fd4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00786fd5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00786fd6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00786fd7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00786fd8 RET */
}
void fn_00786fd9(X86 *RECOMP_CTX c) {
    {   /* 00786fd9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00786fda MOV EBP,ESP */
    {   /* 00786fdc SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 00786fdf LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 00786fe2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786fe3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00786fe4 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00786fe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00786fe8 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00786feb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00786fec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 00786fed FLD double ptr [EAX] */
    {   /* 00786fef FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00786ff2 CALL 0x7904d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x786ff7u);
        recomp_call(c, 0x7904d0u);
        if (c->eip != 0x786ff7u) return;
    }
    c->eip = 0x786ff2u; recomp_jump(c, 0x786ff7u); return;
}
void fn_00786ff7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 00786ff7 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00786ffa LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00786ffd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 00786ffe MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 00787001 ADD EAX,ESI */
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
    {   /* 00787003 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787004 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00787006 CMP dword ptr [EBP + -0x10],0x2d */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078700a SETE AL */
    {   /* 0078700d ADD EAX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xcu));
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
    {   /* 00787010 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787011 CALL 0x790459 */
        c->r[4] -= 4; wr32(c->r[4], 0x787016u);
        recomp_call(c, 0x790459u);
        if (c->eip != 0x787016u) return;
    }
    c->eip = 0x787011u; recomp_jump(c, 0x787016u); return;
}
void fn_00787016(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00787016 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00787019 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078701b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078701c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078701d PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787020 CALL 0x78702e */
        c->r[4] -= 4; wr32(c->r[4], 0x787025u);
        recomp_call(c, 0x78702eu);
        if (c->eip != 0x787025u) return;
    }
    c->eip = 0x787020u; recomp_jump(c, 0x787025u); return;
}
void fn_00787025(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00787025 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00787028 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    {   /* 0078702b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0078702c LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078702d RET */
}
void fn_0078702e(X86 *RECOMP_CTX c) {
    {   /* 0078702e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0078702f MOV EBP,ESP */
    {   /* 00787031 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787032 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 00787033 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 00787036 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 00787039 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0078703a MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0078703d DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078703e CMP byte ptr [EBP + 0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0x14u);
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x787042u; recomp_jump(c, 0x78705eu); return; }  /* 00787042 JE 0x78705e */
    c->eip = 0x787042u; recomp_jump(c, 0x787044u); return;
}
void fn_00787044(X86 *RECOMP_CTX c) {
    {   /* 00787044 CMP EAX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x787047u; recomp_jump(c, 0x78705eu); return; }  /* 00787047 JNE 0x78705e */
    c->eip = 0x787047u; recomp_jump(c, 0x787049u); return;
}
void fn_00787049(X86 *RECOMP_CTX c) {
    {   /* 00787049 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078704b CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078704e SETE CL */
    {   /* 00787051 ADD ECX,EAX */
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
    {   /* 00787053 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = c->r[1];  /* 00787055 MOV EAX,ECX */
    wr8(c->r[0], (uint8_t)(0x30u));  /* 00787057 MOV byte ptr [EAX],0x30 */
    {   /* 0078705a AND byte ptr [EAX + 0x1],0x0 */
        uint32_t ad_ = (c->r[0] + 0x1u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078705e CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[3];  /* 00787061 MOV EDI,EBX */
    if (!c->eflags_zf) { c->eip = 0x787063u; recomp_jump(c, 0x78706bu); return; }  /* 00787063 JNE 0x78706b */
    c->eip = 0x787063u; recomp_jump(c, 0x787065u); return;
}
void fn_0078705e(X86 *RECOMP_CTX c) {
    {   /* 0078705e CMP dword ptr [ESI],0x2d */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[3];  /* 00787061 MOV EDI,EBX */
    if (!c->eflags_zf) { c->eip = 0x787063u; recomp_jump(c, 0x78706bu); return; }  /* 00787063 JNE 0x78706b */
    c->eip = 0x787063u; recomp_jump(c, 0x787065u); return;
}
void fn_00787065(X86 *RECOMP_CTX c) {
    wr8(c->r[3], (uint8_t)(0x2du));  /* 00787065 MOV byte ptr [EBX],0x2d */
    c->r[7] = (c->r[3] + 0x1u);  /* 00787068 LEA EDI,dword ptr [EBX + 0x1] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0078706b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0078706e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x787070u; recomp_jump(c, 0x787082u); return; }  /* 00787070 JG 0x787082 */
    c->eip = 0x787070u; recomp_jump(c, 0x787072u); return;
}
void fn_0078706b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0078706b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0078706e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x787070u; recomp_jump(c, 0x787082u); return; }  /* 00787070 JG 0x787082 */
    c->eip = 0x787070u; recomp_jump(c, 0x787072u); return;
}
void fn_00787072(X86 *RECOMP_CTX c) {
    {   /* 00787072 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787074 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787075 CALL 0x7871b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x78707au);
        recomp_call(c, 0x7871b9u);
        if (c->eip != 0x78707au) return;
    }
    c->eip = 0x787075u; recomp_jump(c, 0x78707au); return;
}
void fn_0078707a(X86 *RECOMP_CTX c) {
    {   /* 0078707a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8(c->r[7], (uint8_t)(0x30u));  /* 0078707b MOV byte ptr [EDI],0x30 */
    {   /* 0078707e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0078707f INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x787080u; recomp_jump(c, 0x787084u); return;  /* 00787080 JMP 0x787084 */
}
void fn_00787082(X86 *RECOMP_CTX c) {
    {   /* 00787082 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00787084 CMP dword ptr [EBP + 0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x787088u; recomp_jump(c, 0x7870ceu); return; }  /* 00787088 JLE 0x7870ce */
    c->eip = 0x787088u; recomp_jump(c, 0x78708au); return;
}
void fn_00787084(X86 *RECOMP_CTX c) {
    {   /* 00787084 CMP dword ptr [EBP + 0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x787088u; recomp_jump(c, 0x7870ceu); return; }  /* 00787088 JLE 0x7870ce */
    c->eip = 0x787088u; recomp_jump(c, 0x78708au); return;
}
void fn_0078708a(X86 *RECOMP_CTX c) {
    {   /* 0078708a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078708c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078708d CALL 0x7871b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x787092u);
        recomp_call(c, 0x7871b9u);
        if (c->eip != 0x787092u) return;
    }
    c->eip = 0x78708du; recomp_jump(c, 0x787092u); return;
}
void fn_00787092(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0x82f430u)) & 0xffu);  /* 00787092 MOV AL,byte ptr [0x82f430] */
    {   /* 00787097 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8(c->r[7], (uint8_t)((uint8_t)c->r[0]));  /* 00787098 MOV byte ptr [EDI],AL */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0078709a MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0078709d INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078709e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0078709f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7870a1u; recomp_jump(c, 0x7870ceu); return; }  /* 007870a1 JGE 0x7870ce */
    c->eip = 0x7870a1u; recomp_jump(c, 0x7870a3u); return;
}
void fn_007870a3(X86 *RECOMP_CTX c) {
    {   /* 007870a3 CMP byte ptr [EBP + 0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0x14u);
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7870a7u; recomp_jump(c, 0x7870adu); return; }  /* 007870a7 JE 0x7870ad */
    c->eip = 0x7870a7u; recomp_jump(c, 0x7870a9u); return;
}
void fn_007870a9(X86 *RECOMP_CTX c) {
    {   /* 007870a9 NEG ESI */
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
    c->eip = 0x7870abu; recomp_jump(c, 0x7870b4u); return;  /* 007870ab JMP 0x7870b4 */
}
void fn_007870ad(X86 *RECOMP_CTX c) {
    {   /* 007870ad NEG ESI */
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
    {   /* 007870af CMP dword ptr [EBP + 0xc],ESI */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7870b2u; recomp_jump(c, 0x7870b7u); return; }  /* 007870b2 JL 0x7870b7 */
    c->eip = 0x7870b2u; recomp_jump(c, 0x7870b4u); return;
}
void fn_007870b4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[6]));  /* 007870b4 MOV dword ptr [EBP + 0xc],ESI */
    {   /* 007870b7 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870bb CALL 0x7871b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x7870c0u);
        recomp_call(c, 0x7871b9u);
        if (c->eip != 0x7870c0u) return;
    }
    c->eip = 0x7870bbu; recomp_jump(c, 0x7870c0u); return;
}
void fn_007870b7(X86 *RECOMP_CTX c) {
    {   /* 007870b7 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870bb CALL 0x7871b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x7870c0u);
        recomp_call(c, 0x7871b9u);
        if (c->eip != 0x7870c0u) return;
    }
    c->eip = 0x7870bbu; recomp_jump(c, 0x7870c0u); return;
}
void fn_007870c0(X86 *RECOMP_CTX c) {
    {   /* 007870c0 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870c3 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870c6 CALL 0x78fcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7870cbu);
        recomp_call(c, 0x78fcf0u);
        if (c->eip != 0x7870cbu) return;
    }
    c->eip = 0x7870c6u; recomp_jump(c, 0x7870cbu); return;
}
void fn_007870cb(X86 *RECOMP_CTX c) {
    {   /* 007870cb ADD ESP,0x14 */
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
    {   /* 007870ce POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 007870cf MOV EAX,EBX */
    {   /* 007870d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007870d2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007870d3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007870d4 RET */
}
void fn_007870ce(X86 *RECOMP_CTX c) {
    {   /* 007870ce POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 007870cf MOV EAX,EBX */
    {   /* 007870d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007870d2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007870d3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007870d4 RET */
}
void fn_007870d5(X86 *RECOMP_CTX c) {
    {   /* 007870d5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007870d6 MOV EBP,ESP */
    {   /* 007870d8 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 007870db PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 007870dd LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 007870e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 007870e2 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 007870e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007870e6 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007870e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007870ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 007870eb FLD double ptr [EAX] */
    {   /* 007870ed FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 007870f0 CALL 0x7904d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7870f5u);
        recomp_call(c, 0x7904d0u);
        if (c->eip != 0x7870f5u) return;
    }
    c->eip = 0x7870f0u; recomp_jump(c, 0x7870f5u); return;
}
void fn_007870f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 007870f5 MOV EAX,dword ptr [EBP + -0xc] */
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 007870f8 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[6] = (c->r[0] + 0xffffffffu);  /* 007870fb LEA ESI,dword ptr [EAX + -0x1] */
    {   /* 007870fe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00787100 CMP dword ptr [EBP + -0x10],0x2d */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t a_ = rd32(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00787104 SETE AL */
    {   /* 00787107 ADD EAX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xcu));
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
    c->r[7] = c->r[0];  /* 0078710a MOV EDI,EAX */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0078710c LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0078710f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787110 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787111 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787112 CALL 0x790459 */
        c->r[4] -= 4; wr32(c->r[4], 0x787117u);
        recomp_call(c, 0x790459u);
        if (c->eip != 0x787117u) return;
    }
    c->eip = 0x787112u; recomp_jump(c, 0x787117u); return;
}
void fn_00787117(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 00787117 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0078711a ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 0078711d DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078711e CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 00787120 SETL CL */
    {   /* 00787123 CMP EAX,-0x4 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x787126u; recomp_jump(c, 0x78714eu); return; }  /* 00787126 JL 0x78714e */
    c->eip = 0x787126u; recomp_jump(c, 0x787128u); return;
}
void fn_00787128(X86 *RECOMP_CTX c) {
    {   /* 00787128 CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x78712au; recomp_jump(c, 0x78714eu); return; }  /* 0078712a JGE 0x78714e */
    c->eip = 0x78712au; recomp_jump(c, 0x78712cu); return;
}
void fn_0078712c(X86 *RECOMP_CTX c) {
    {   /* 0078712c TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78712eu; recomp_jump(c, 0x78713au); return; }  /* 0078712e JE 0x78713a */
    c->eip = 0x78712eu; recomp_jump(c, 0x787130u); return;
}
void fn_00787130(X86 *RECOMP_CTX c) {
L_00787130: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 00787130 MOV AL,byte ptr [EDI] */
    {   /* 00787132 INC EDI */
        uint32_t a_ = c->r[7], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00787133 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_00787130; }  /* 00787135 JNE 0x787130 */
    c->eip = 0x787135u; recomp_jump(c, 0x787137u); return;
}
void fn_00787137(X86 *RECOMP_CTX c) {
    {   /* 00787137 AND byte ptr [EDI + -0x2],AL */
        uint32_t ad_ = (c->r[7] + 0xfffffffeu);
        uint32_t r_ = (rd8(ad_) & (uint8_t)c->r[0]) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0078713a LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0078713d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078713f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787140 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787141 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787144 CALL 0x78702e */
        c->r[4] -= 4; wr32(c->r[4], 0x787149u);
        recomp_call(c, 0x78702eu);
        if (c->eip != 0x787149u) return;
    }
    c->eip = 0x787144u; recomp_jump(c, 0x787149u); return;
}
void fn_0078713a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0078713a LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0078713d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078713f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787140 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787141 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787144 CALL 0x78702e */
        c->r[4] -= 4; wr32(c->r[4], 0x787149u);
        recomp_call(c, 0x78702eu);
        if (c->eip != 0x787149u) return;
    }
    c->eip = 0x787144u; recomp_jump(c, 0x787149u); return;
}
void fn_00787149(X86 *RECOMP_CTX c) {
    {   /* 00787149 ADD ESP,0x10 */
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
    c->eip = 0x78714cu; recomp_jump(c, 0x787163u); return;  /* 0078714c JMP 0x787163 */
}
void fn_0078714e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0078714e LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00787151 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787153 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787154 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787157 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787158 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078715b CALL 0x786f17 */
        c->r[4] -= 4; wr32(c->r[4], 0x787160u);
        recomp_call(c, 0x786f17u);
        if (c->eip != 0x787160u) return;
    }
    c->eip = 0x78715bu; recomp_jump(c, 0x787160u); return;
}
void fn_00787160(X86 *RECOMP_CTX c) {
    {   /* 00787160 ADD ESP,0x14 */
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
    {   /* 00787163 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00787164 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00787165 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00787166 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00787167 RET */
}
void fn_00787163(X86 *RECOMP_CTX c) {
    {   /* 00787163 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00787164 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00787165 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00787166 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00787167 RET */
}
void fn_00787168(X86 *RECOMP_CTX c) {
    {   /* 00787168 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00787169 MOV EBP,ESP */
    {   /* 0078716b CMP dword ptr [EBP + 0x10],0x65 */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78716fu; recomp_jump(c, 0x7871a3u); return; }  /* 0078716f JE 0x7871a3 */
    c->eip = 0x78716fu; recomp_jump(c, 0x787171u); return;
}
void fn_00787171(X86 *RECOMP_CTX c) {
    {   /* 00787171 CMP dword ptr [EBP + 0x10],0x45 */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x45u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x787175u; recomp_jump(c, 0x7871a3u); return; }  /* 00787175 JE 0x7871a3 */
    c->eip = 0x787175u; recomp_jump(c, 0x787177u); return;
}
void fn_00787177(X86 *RECOMP_CTX c) {
    {   /* 00787177 CMP dword ptr [EBP + 0x10],0x66 */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x66u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78717bu; recomp_jump(c, 0x787190u); return; }  /* 0078717b JNE 0x787190 */
    c->eip = 0x78717bu; recomp_jump(c, 0x78717du); return;
}
void fn_0078717d(X86 *RECOMP_CTX c) {
    {   /* 0078717d PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787180 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787183 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787186 CALL 0x786fd9 */
        c->r[4] -= 4; wr32(c->r[4], 0x78718bu);
        recomp_call(c, 0x786fd9u);
        if (c->eip != 0x78718bu) return;
    }
    c->eip = 0x787186u; recomp_jump(c, 0x78718bu); return;
}
void fn_0078718b(X86 *RECOMP_CTX c) {
    {   /* 0078718b ADD ESP,0xc */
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
    {   /* 0078718e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078718f RET */
}
void fn_00787190(X86 *RECOMP_CTX c) {
    {   /* 00787190 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787193 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787196 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00787199 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078719c CALL 0x7870d5 */
        c->r[4] -= 4; wr32(c->r[4], 0x7871a1u);
        recomp_call(c, 0x7870d5u);
        if (c->eip != 0x7871a1u) return;
    }
    c->eip = 0x78719cu; recomp_jump(c, 0x7871a1u); return;
}
void fn_007871a1(X86 *RECOMP_CTX c) {
    c->eip = 0x7871a1u; recomp_jump(c, 0x7871b4u); return;  /* 007871a1 JMP 0x7871b4 */
}
void fn_007871a3(X86 *RECOMP_CTX c) {
    {   /* 007871a3 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871a6 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871a9 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871ac PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871af CALL 0x786eb6 */
        c->r[4] -= 4; wr32(c->r[4], 0x7871b4u);
        recomp_call(c, 0x786eb6u);
        if (c->eip != 0x7871b4u) return;
    }
    c->eip = 0x7871afu; recomp_jump(c, 0x7871b4u); return;
}
void fn_007871b4(X86 *RECOMP_CTX c) {
    {   /* 007871b4 ADD ESP,0x10 */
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
    {   /* 007871b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007871b8 RET */
}
void fn_007871b9(X86 *RECOMP_CTX c) {
    {   /* 007871b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007871ba MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007871be TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7871c0u; recomp_jump(c, 0x7871dcu); return; }  /* 007871c0 JE 0x7871dc */
    c->eip = 0x7871c0u; recomp_jump(c, 0x7871c2u); return;
}
void fn_007871c2(X86 *RECOMP_CTX c) {
    {   /* 007871c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007871c3 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007871c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871c8 CALL 0x789830 */
        c->r[4] -= 4; wr32(c->r[4], 0x7871cdu);
        recomp_call(c, 0x789830u);
        if (c->eip != 0x7871cdu) return;
    }
    c->eip = 0x7871c8u; recomp_jump(c, 0x7871cdu); return;
}
void fn_007871cd(X86 *RECOMP_CTX c) {
    {   /* 007871cd INC EAX */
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
    {   /* 007871ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871d0 ADD ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 007871d2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007871d3 CALL 0x783290 */
        c->r[4] -= 4; wr32(c->r[4], 0x7871d8u);
        recomp_call(c, 0x783290u);
        if (c->eip != 0x7871d8u) return;
    }
    c->eip = 0x7871d3u; recomp_jump(c, 0x7871d8u); return;
}
void fn_007871d8(X86 *RECOMP_CTX c) {
    {   /* 007871d8 ADD ESP,0x10 */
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
    {   /* 007871db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007871dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007871dd RET */
}
void fn_007871dc(X86 *RECOMP_CTX c) {
    {   /* 007871dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007871dd RET */
}
void fn_00790459(X86 *RECOMP_CTX c) {
    {   /* 00790459 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0079045a MOV EBP,ESP */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0079045c MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0079045f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 00790460 MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 00790463 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00790464 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 00790467 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 0079046a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x1u);  /* 0079046b LEA EDI,dword ptr [ESI + 0x1] */
    wr8(c->r[6], (uint8_t)(0x30u));  /* 0079046e MOV byte ptr [ESI],0x30 */
    {   /* 00790471 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 00790473 MOV EAX,EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x790475u; recomp_jump(c, 0x790496u); return; }  /* 00790475 JLE 0x790496 */
    c->eip = 0x790475u; recomp_jump(c, 0x790477u); return;
}
void fn_00790477(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 00790477 MOV dword ptr [EBP + 0x8],EBX */
    {   /* 0079047a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0079047c MOV DL,byte ptr [ECX] */
    {   /* 0079047e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x790480u; recomp_jump(c, 0x790488u); return; }  /* 00790480 JE 0x790488 */
    c->eip = 0x790480u; recomp_jump(c, 0x790482u); return;
}
void fn_0079047c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0079047c MOV DL,byte ptr [ECX] */
    {   /* 0079047e TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x790480u; recomp_jump(c, 0x790488u); return; }  /* 00790480 JE 0x790488 */
    c->eip = 0x790480u; recomp_jump(c, 0x790482u); return;
}
void fn_00790482(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[2]);  /* 00790482 MOVSX EDX,DL */
    {   /* 00790485 INC ECX */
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
    c->eip = 0x790486u; recomp_jump(c, 0x79048bu); return;  /* 00790486 JMP 0x79048b */
}
void fn_00790488(X86 *RECOMP_CTX c) {
    {   /* 00790488 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079048a POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0079048b MOV byte ptr [EAX],DL */
    {   /* 0079048d INC EAX */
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
    {   /* 0079048e DEC dword ptr [EBP + 0x8] */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x790491u; recomp_jump(c, 0x79047cu); return; }  /* 00790491 JNE 0x79047c */
    c->eip = 0x790491u; recomp_jump(c, 0x790493u); return;
}
void fn_0079048b(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0079048b MOV byte ptr [EAX],DL */
    {   /* 0079048d INC EAX */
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
    {   /* 0079048e DEC dword ptr [EBP + 0x8] */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x790491u; recomp_jump(c, 0x79047cu); return; }  /* 00790491 JNE 0x79047c */
    c->eip = 0x790491u; recomp_jump(c, 0x790493u); return;
}
void fn_00790493(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 00790493 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 00790496 AND byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00790499 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x79049bu; recomp_jump(c, 0x7904afu); return; }  /* 0079049b JL 0x7904af */
    c->eip = 0x79049bu; recomp_jump(c, 0x79049du); return;
}
void fn_00790496(X86 *RECOMP_CTX c) {
    {   /* 00790496 AND byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00790499 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x79049bu; recomp_jump(c, 0x7904afu); return; }  /* 0079049b JL 0x7904af */
    c->eip = 0x79049bu; recomp_jump(c, 0x79049du); return;
}
void fn_0079049d(X86 *RECOMP_CTX c) {
    {   /* 0079049d CMP byte ptr [ECX],0x35 */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = 0x35u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7904a0u; recomp_jump(c, 0x7904afu); return; }  /* 007904a0 JL 0x7904af */
    c->eip = 0x7904a0u; recomp_jump(c, 0x7904a2u); return;
}
void fn_007904a2(X86 *RECOMP_CTX c) {
    {   /* 007904a2 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007904a3 CMP byte ptr [EAX],0x39 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7904a6u; recomp_jump(c, 0x7904adu); return; }  /* 007904a6 JNE 0x7904ad */
    c->eip = 0x7904a6u; recomp_jump(c, 0x7904a8u); return;
}
void fn_007904a8(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x30u));  /* 007904a8 MOV byte ptr [EAX],0x30 */
    c->eip = 0x7904abu; recomp_jump(c, 0x7904a2u); return;  /* 007904ab JMP 0x7904a2 */
}
void fn_007904ad(X86 *RECOMP_CTX c) {
    {   /* 007904ad INC byte ptr [EAX] */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007904af CMP byte ptr [ESI],0x31 */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7904b2u; recomp_jump(c, 0x7904b9u); return; }  /* 007904b2 JNE 0x7904b9 */
    c->eip = 0x7904b2u; recomp_jump(c, 0x7904b4u); return;
}
void fn_007904af(X86 *RECOMP_CTX c) {
    {   /* 007904af CMP byte ptr [ESI],0x31 */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd8(ad_), b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7904b2u; recomp_jump(c, 0x7904b9u); return; }  /* 007904b2 JNE 0x7904b9 */
    c->eip = 0x7904b2u; recomp_jump(c, 0x7904b4u); return;
}
void fn_007904b4(X86 *RECOMP_CTX c) {
    {   /* 007904b4 INC dword ptr [EDX + 0x4] */
        uint32_t ad_ = (c->r[2] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7904b7u; recomp_jump(c, 0x7904cbu); return;  /* 007904b7 JMP 0x7904cb */
}
void fn_007904b9(X86 *RECOMP_CTX c) {
    {   /* 007904b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904ba CALL 0x789830 */
        c->r[4] -= 4; wr32(c->r[4], 0x7904bfu);
        recomp_call(c, 0x789830u);
        if (c->eip != 0x7904bfu) return;
    }
    c->eip = 0x7904bau; recomp_jump(c, 0x7904bfu); return;
}
void fn_007904bf(X86 *RECOMP_CTX c) {
    {   /* 007904bf INC EAX */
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
    {   /* 007904c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904c3 CALL 0x783290 */
        c->r[4] -= 4; wr32(c->r[4], 0x7904c8u);
        recomp_call(c, 0x783290u);
        if (c->eip != 0x7904c8u) return;
    }
    c->eip = 0x7904c3u; recomp_jump(c, 0x7904c8u); return;
}
void fn_007904c8(X86 *RECOMP_CTX c) {
    {   /* 007904c8 ADD ESP,0x10 */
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
    {   /* 007904cb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007904cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007904cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007904ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007904cf RET */
}
void fn_007904cb(X86 *RECOMP_CTX c) {
    {   /* 007904cb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007904cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007904cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007904ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007904cf RET */
}
void fn_007904d0(X86 *RECOMP_CTX c) {
    {   /* 007904d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007904d1 MOV EBP,ESP */
    {   /* 007904d3 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 007904d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x8u);  /* 007904d7 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 007904da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 007904dc LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 007904df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904e0 CALL 0x79052c */
        c->r[4] -= 4; wr32(c->r[4], 0x7904e5u);
        recomp_call(c, 0x79052cu);
        if (c->eip != 0x7904e5u) return;
    }
    c->eip = 0x7904e0u; recomp_jump(c, 0x7904e5u); return;
}
void fn_007904e5(X86 *RECOMP_CTX c) {
    {   /* 007904e5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 007904e6 LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 007904e9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[6] = (c->r[5] + 0xfffffff4u);  /* 007904ea LEA ESI,dword ptr [EBP + -0xc] */
    {   /* 007904ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904f0 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007904f2 SUB ESP,0xc */
        uint32_t a_ = c->r[4], b_ = 0xcu;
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
    c->r[7] = c->r[4];  /* 007904f5 MOV EDI,ESP */
    movsd(c);  /* 007904f7 MOVSD */
    movsd(c);  /* 007904f8 MOVSD */
    movsw(c);  /* 007904f9 MOVSW */
    {   /* 007904fb CALL 0x794c7f */
        c->r[4] -= 4; wr32(c->r[4], 0x790500u);
        recomp_call(c, 0x794c7fu);
        if (c->eip != 0x790500u) return;
    }
    c->eip = 0x7904fbu; recomp_jump(c, 0x790500u); return;
}
void fn_00790500(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 00790500 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 00790503 MOV EDI,dword ptr [EBP + 0x14] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00790506 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[5] + 0xffffffdau)));  /* 00790509 MOVSX EAX,byte ptr [EBP + -0x26] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0079050d MOV dword ptr [ESI],EAX */
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[5] + 0xffffffd8u)));  /* 0079050f MOVSX EAX,word ptr [EBP + -0x28] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00790513 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = (c->r[5] + 0xffffffdcu);  /* 00790516 LEA EAX,dword ptr [EBP + -0x24] */
    {   /* 00790519 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079051a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079051b CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x790520u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x790520u) return;
    }
    c->eip = 0x79051bu; recomp_jump(c, 0x790520u); return;
}
void fn_00790520(X86 *RECOMP_CTX c) {
    {   /* 00790520 ADD ESP,0x20 */
        uint32_t a_ = c->r[4], b_ = 0x20u;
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 00790523 MOV dword ptr [ESI + 0xc],EDI */
    c->r[0] = c->r[6];  /* 00790526 MOV EAX,ESI */
    {   /* 00790528 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00790529 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0079052a LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0079052b RET */
}
void fn_0079052c(X86 *RECOMP_CTX c) {
    {   /* 0079052c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0079052d MOV EBP,ESP */
    {   /* 0079052f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 00790530 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 00790533 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00790534 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00790535 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x6u))) & 0xffffu);  /* 00790536 MOV AX,word ptr [EDX + 0x6] */
    c->r[7] = 0x7ffu;  /* 0079053a MOV EDI,0x7ff */
    c->r[1] = c->r[0];  /* 0079053f MOV ECX,EAX */
    {   /* 00790541 AND EAX,0x8000 */
        uint32_t r_ = (c->r[0] & 0x8000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = shr32_f(c, c->r[1], 0x4u);  /* 00790546 SHR ECX,0x4 */
    {   /* 00790549 AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0079054b MOV dword ptr [EBP + 0xc],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0079054e MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32(c->r[2]);  /* 00790551 MOV EDX,dword ptr [EDX] */
    c->r[3] = (uint32_t)((uint16_t)c->r[1]);  /* 00790553 MOVZX EBX,CX */
    c->r[6] = 0x80000000u;  /* 00790556 MOV ESI,0x80000000 */
    {   /* 0079055b AND EAX,0xfffff */
        uint32_t r_ = (c->r[0] & 0xfffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00790560 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 00790562 MOV dword ptr [EBP + -0x4],ESI */
    if (c->eflags_zf) { c->eip = 0x790565u; recomp_jump(c, 0x79057au); return; }  /* 00790565 JE 0x79057a */
    c->eip = 0x790565u; recomp_jump(c, 0x790567u); return;
}
void fn_00790567(X86 *RECOMP_CTX c) {
    {   /* 00790567 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x790569u; recomp_jump(c, 0x790573u); return; }  /* 00790569 JE 0x790573 */
    c->eip = 0x790569u; recomp_jump(c, 0x79056bu); return;
}
void fn_0079056b(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0x3c00u);  /* 0079056b LEA EDI,dword ptr [ECX + 0x3c00] */
    c->eip = 0x790571u; recomp_jump(c, 0x79059bu); return;  /* 00790571 JMP 0x79059b */
}
void fn_00790573(X86 *RECOMP_CTX c) {
    c->r[7] = 0x7fffu;  /* 00790573 MOV EDI,0x7fff */
    c->eip = 0x790578u; recomp_jump(c, 0x79059bu); return;  /* 00790578 JMP 0x79059b */
}
void fn_0079057a(X86 *RECOMP_CTX c) {
    {   /* 0079057a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079057c CMP EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x79057eu; recomp_jump(c, 0x790592u); return; }  /* 0079057e JNE 0x790592 */
    c->eip = 0x79057eu; recomp_jump(c, 0x790580u); return;
}
void fn_00790580(X86 *RECOMP_CTX c) {
    {   /* 00790580 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x790582u; recomp_jump(c, 0x790592u); return; }  /* 00790582 JNE 0x790592 */
    c->eip = 0x790582u; recomp_jump(c, 0x790584u); return;
}
void fn_00790584(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00790584 MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00790587 MOV dword ptr [EAX + 0x4],EBX */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0079058a MOV dword ptr [EAX],EBX */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 0079058c MOV word ptr [EAX + 0x8],BX */
    c->eip = 0x790590u; recomp_jump(c, 0x7905ddu); return;  /* 00790590 JMP 0x7905dd */
}
void fn_00790592(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0x3c01u);  /* 00790592 LEA EDI,dword ptr [ECX + 0x3c01] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 00790598 MOV dword ptr [EBP + -0x4],EBX */
    c->r[1] = c->r[2];  /* 0079059b MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0079059d SHR ECX,0x15 */
    c->r[0] = shl32_f(c, c->r[0], 0xbu);  /* 007905a0 SHL EAX,0xb */
    {   /* 007905a3 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007905a5 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007905a8 OR ECX,dword ptr [EBP + -0x4] */
        uint32_t r_ = (c->r[1] | rd32((c->r[5] + 0xfffffffcu))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0xbu);  /* 007905ab SHL EDX,0xb */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 007905ae MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 007905b1 MOV dword ptr [EAX],EDX */
    {   /* 007905b3 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7905b5u; recomp_jump(c, 0x7905d4u); return; }  /* 007905b5 JNE 0x7905d4 */
    c->eip = 0x7905b5u; recomp_jump(c, 0x7905b7u); return;
}
void fn_0079059b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0079059b MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0079059d SHR ECX,0x15 */
    c->r[0] = shl32_f(c, c->r[0], 0xbu);  /* 007905a0 SHL EAX,0xb */
    {   /* 007905a3 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007905a5 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007905a8 OR ECX,dword ptr [EBP + -0x4] */
        uint32_t r_ = (c->r[1] | rd32((c->r[5] + 0xfffffffcu))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0xbu);  /* 007905ab SHL EDX,0xb */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 007905ae MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 007905b1 MOV dword ptr [EAX],EDX */
    {   /* 007905b3 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7905b5u; recomp_jump(c, 0x7905d4u); return; }  /* 007905b5 JNE 0x7905d4 */
    c->eip = 0x7905b5u; recomp_jump(c, 0x7905b7u); return;
}
void fn_007905b3(X86 *RECOMP_CTX c) {
    {   /* 007905b3 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7905b5u; recomp_jump(c, 0x7905d4u); return; }  /* 007905b5 JNE 0x7905d4 */
    c->eip = 0x7905b5u; recomp_jump(c, 0x7905b7u); return;
}
void fn_007905b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 007905b7 MOV EDX,dword ptr [EAX] */
    {   /* 007905b9 ADD ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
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
    c->r[3] = c->r[2];  /* 007905bb MOV EBX,EDX */
    c->r[3] = shr32_f(c, c->r[3], 0x1fu);  /* 007905bd SHR EBX,0x1f */
    {   /* 007905c0 OR EBX,ECX */
        uint32_t r_ = (c->r[3] | c->r[1]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[2] + c->r[2]);  /* 007905c2 LEA ECX,dword ptr [EDX + EDX*0x1] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007905c5 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 007905c7 MOV dword ptr [EAX + 0x4],EBX */
    {   /* 007905ca ADD EDI,0xffff */
        uint32_t a_ = c->r[7], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 007905d0 MOV ECX,EBX */
    c->eip = 0x7905d2u; recomp_jump(c, 0x7905b3u); return;  /* 007905d2 JMP 0x7905b3 */
}
void fn_007905d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007905d4 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 007905d7 OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[1]));  /* 007905d9 MOV word ptr [EAX + 0x8],CX */
    {   /* 007905dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007905de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007905df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007905e0 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007905e1 RET */
}
void fn_007905dd(X86 *RECOMP_CTX c) {
    {   /* 007905dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007905de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007905df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007905e0 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007905e1 RET */
}
void fn_00794c7f(X86 *RECOMP_CTX c) {
    {   /* 00794c7f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00794c80 MOV EBP,ESP */
    {   /* 00794c82 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 00794c85 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 00794c88 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x1cu));  /* 00794c89 MOV EBX,dword ptr [EBP + 0x1c] */
    {   /* 00794c8c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00794c8d MOV ECX,EAX */
    c->r[6] = 0x7fffu;  /* 00794c8f MOV ESI,0x7fff */
    {   /* 00794c94 AND ECX,0x8000 */
        uint32_t r_ = (c->r[1] & 0x8000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794c9a AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794c9c TEST CX,CX */
        uint32_t r_ = ((uint16_t)c->r[1] & (uint16_t)c->r[1]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794c9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xffffffe4u), (uint8_t)(0xccu));  /* 00794ca0 MOV byte ptr [EBP + -0x1c],0xcc */
    wr8((c->r[5] + 0xffffffe5u), (uint8_t)(0xccu));  /* 00794ca4 MOV byte ptr [EBP + -0x1b],0xcc */
    wr8((c->r[5] + 0xffffffe6u), (uint8_t)(0xccu));  /* 00794ca8 MOV byte ptr [EBP + -0x1a],0xcc */
    wr8((c->r[5] + 0xffffffe7u), (uint8_t)(0xccu));  /* 00794cac MOV byte ptr [EBP + -0x19],0xcc */
    wr8((c->r[5] + 0xffffffe8u), (uint8_t)(0xccu));  /* 00794cb0 MOV byte ptr [EBP + -0x18],0xcc */
    wr8((c->r[5] + 0xffffffe9u), (uint8_t)(0xccu));  /* 00794cb4 MOV byte ptr [EBP + -0x17],0xcc */
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0xccu));  /* 00794cb8 MOV byte ptr [EBP + -0x16],0xcc */
    wr8((c->r[5] + 0xffffffebu), (uint8_t)(0xccu));  /* 00794cbc MOV byte ptr [EBP + -0x15],0xcc */
    wr8((c->r[5] + 0xffffffecu), (uint8_t)(0xccu));  /* 00794cc0 MOV byte ptr [EBP + -0x14],0xcc */
    wr8((c->r[5] + 0xffffffedu), (uint8_t)(0xccu));  /* 00794cc4 MOV byte ptr [EBP + -0x13],0xcc */
    wr8((c->r[5] + 0xffffffeeu), (uint8_t)(0xfbu));  /* 00794cc8 MOV byte ptr [EBP + -0x12],0xfb */
    wr8((c->r[5] + 0xffffffefu), (uint8_t)(0x3fu));  /* 00794ccc MOV byte ptr [EBP + -0x11],0x3f */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 00794cd0 MOV dword ptr [EBP + -0x4],0x1 */
    c->r[2] = c->r[0];  /* 00794cd7 MOV EDX,EAX */
    if (c->eflags_zf) { c->eip = 0x794cd9u; recomp_jump(c, 0x794ce1u); return; }  /* 00794cd9 JE 0x794ce1 */
    c->eip = 0x794cd9u; recomp_jump(c, 0x794cdbu); return;
}
void fn_00794cdb(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x2u), (uint8_t)(0x2du));  /* 00794cdb MOV byte ptr [EBX + 0x2],0x2d */
    c->eip = 0x794cdfu; recomp_jump(c, 0x794ce5u); return;  /* 00794cdf JMP 0x794ce5 */
}
void fn_00794ce1(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 00794ce1 MOV byte ptr [EBX + 0x2],0x20 */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 00794ce5 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 00794ce8 TEST DX,DX */
        uint32_t r_ = ((uint16_t)c->r[2] & (uint16_t)c->r[2]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794cebu; recomp_jump(c, 0x794d0bu); return; }  /* 00794ceb JNE 0x794d0b */
    c->eip = 0x794cebu; recomp_jump(c, 0x794cedu); return;
}
void fn_00794ce5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 00794ce5 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 00794ce8 TEST DX,DX */
        uint32_t r_ = ((uint16_t)c->r[2] & (uint16_t)c->r[2]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794cebu; recomp_jump(c, 0x794d0bu); return; }  /* 00794ceb JNE 0x794d0b */
    c->eip = 0x794cebu; recomp_jump(c, 0x794cedu); return;
}
void fn_00794ced(X86 *RECOMP_CTX c) {
    {   /* 00794ced TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794cefu; recomp_jump(c, 0x794d0bu); return; }  /* 00794cef JNE 0x794d0b */
    c->eip = 0x794cefu; recomp_jump(c, 0x794cf1u); return;
}
void fn_00794cf1(X86 *RECOMP_CTX c) {
    {   /* 00794cf1 CMP dword ptr [EBP + 0x8],EDI */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794cf4u; recomp_jump(c, 0x794d0bu); return; }  /* 00794cf4 JNE 0x794d0b */
    c->eip = 0x794cf4u; recomp_jump(c, 0x794cf6u); return;
}
void fn_00794cf6(X86 *RECOMP_CTX c) {
    {   /* 00794cf6 AND word ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 00794cfa MOV byte ptr [EBX + 0x2],0x20 */
    wr8((c->r[3] + 0x3u), (uint8_t)(0x1u));  /* 00794cfe MOV byte ptr [EBX + 0x3],0x1 */
    wr8((c->r[3] + 0x4u), (uint8_t)(0x30u));  /* 00794d02 MOV byte ptr [EBX + 0x4],0x30 */
    c->eip = 0x794d06u; recomp_jump(c, 0x794f09u); return;  /* 00794d06 JMP 0x794f09 */
}
void fn_00794d0b(X86 *RECOMP_CTX c) {
    {   /* 00794d0b CMP DX,SI */
        uint32_t a_ = (uint16_t)c->r[2], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794d0eu; recomp_jump(c, 0x794d8au); return; }  /* 00794d0e JNE 0x794d8a */
    c->eip = 0x794d0eu; recomp_jump(c, 0x794d10u); return;
}
void fn_00794d10(X86 *RECOMP_CTX c) {
    c->r[0] = 0x80000000u;  /* 00794d10 MOV EAX,0x80000000 */
    wr16(c->r[3], (uint16_t)(0x1u));  /* 00794d15 MOV word ptr [EBX],0x1 */
    {   /* 00794d1a CMP EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794d1cu; recomp_jump(c, 0x794d24u); return; }  /* 00794d1c JNE 0x794d24 */
    c->eip = 0x794d1cu; recomp_jump(c, 0x794d1eu); return;
}
void fn_00794d1e(X86 *RECOMP_CTX c) {
    {   /* 00794d1e CMP dword ptr [EBP + 0x8],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x794d22u; recomp_jump(c, 0x794d33u); return; }  /* 00794d22 JE 0x794d33 */
    c->eip = 0x794d22u; recomp_jump(c, 0x794d24u); return;
}
void fn_00794d24(X86 *RECOMP_CTX c) {
    {   /* 00794d24 TEST EDI,0x40000000 */
        uint32_t r_ = (c->r[7] & 0x40000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794d2au; recomp_jump(c, 0x794d33u); return; }  /* 00794d2a JNE 0x794d33 */
    c->eip = 0x794d2au; recomp_jump(c, 0x794d2cu); return;
}
void fn_00794d2c(X86 *RECOMP_CTX c) {
    {   /* 00794d2c PUSH 0x7b248c */
        uint32_t v_ = 0x7b248cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x794d31u; recomp_jump(c, 0x794d79u); return;  /* 00794d31 JMP 0x794d79 */
}
void fn_00794d33(X86 *RECOMP_CTX c) {
    {   /* 00794d33 TEST CX,CX */
        uint32_t r_ = ((uint16_t)c->r[1] & (uint16_t)c->r[1]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x794d36u; recomp_jump(c, 0x794d4du); return; }  /* 00794d36 JE 0x794d4d */
    c->eip = 0x794d36u; recomp_jump(c, 0x794d38u); return;
}
void fn_00794d38(X86 *RECOMP_CTX c) {
    {   /* 00794d38 CMP EDI,0xc0000000 */
        uint32_t a_ = c->r[7], b_ = 0xc0000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794d3eu; recomp_jump(c, 0x794d4du); return; }  /* 00794d3e JNE 0x794d4d */
    c->eip = 0x794d3eu; recomp_jump(c, 0x794d40u); return;
}
void fn_00794d40(X86 *RECOMP_CTX c) {
    {   /* 00794d40 CMP dword ptr [EBP + 0x8],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x794d44u; recomp_jump(c, 0x794d74u); return; }  /* 00794d44 JNE 0x794d74 */
    c->eip = 0x794d44u; recomp_jump(c, 0x794d46u); return;
}
void fn_00794d46(X86 *RECOMP_CTX c) {
    {   /* 00794d46 PUSH 0x7b2484 */
        uint32_t v_ = 0x7b2484u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x794d4bu; recomp_jump(c, 0x794d5cu); return;  /* 00794d4b JMP 0x794d5c */
}
void fn_00794d4d(X86 *RECOMP_CTX c) {
    {   /* 00794d4d CMP EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794d4fu; recomp_jump(c, 0x794d74u); return; }  /* 00794d4f JNE 0x794d74 */
    c->eip = 0x794d4fu; recomp_jump(c, 0x794d51u); return;
}
void fn_00794d51(X86 *RECOMP_CTX c) {
    {   /* 00794d51 CMP dword ptr [EBP + 0x8],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x794d55u; recomp_jump(c, 0x794d74u); return; }  /* 00794d55 JNE 0x794d74 */
    c->eip = 0x794d55u; recomp_jump(c, 0x794d57u); return;
}
void fn_00794d57(X86 *RECOMP_CTX c) {
    {   /* 00794d57 PUSH 0x7b247c */
        uint32_t v_ = 0x7b247cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x4u);  /* 00794d5c LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00794d5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794d60 CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x794d65u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x794d65u) return;
    }
    c->eip = 0x794d60u; recomp_jump(c, 0x794d65u); return;
}
void fn_00794d5c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 00794d5c LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00794d5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794d60 CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x794d65u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x794d65u) return;
    }
    c->eip = 0x794d60u; recomp_jump(c, 0x794d65u); return;
}
void fn_00794d65(X86 *RECOMP_CTX c) {
    {   /* 00794d65 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8((c->r[3] + 0x3u), (uint8_t)(0x5u));  /* 00794d66 MOV byte ptr [EBX + 0x3],0x5 */
    {   /* 00794d6a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00794d6b AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x794d6fu; recomp_jump(c, 0x794ee2u); return;  /* 00794d6f JMP 0x794ee2 */
}
void fn_00794d6b(X86 *RECOMP_CTX c) {
    {   /* 00794d6b AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x794d6fu; recomp_jump(c, 0x794ee2u); return;  /* 00794d6f JMP 0x794ee2 */
}
void fn_00794d74(X86 *RECOMP_CTX c) {
    {   /* 00794d74 PUSH 0x7b2474 */
        uint32_t v_ = 0x7b2474u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x4u);  /* 00794d79 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00794d7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794d7d CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x794d82u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x794d82u) return;
    }
    c->eip = 0x794d7du; recomp_jump(c, 0x794d82u); return;
}
void fn_00794d79(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 00794d79 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00794d7c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794d7d CALL 0x78d6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x794d82u);
        recomp_call(c, 0x78d6e0u);
        if (c->eip != 0x794d82u) return;
    }
    c->eip = 0x794d7du; recomp_jump(c, 0x794d82u); return;
}
void fn_00794d82(X86 *RECOMP_CTX c) {
    {   /* 00794d82 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8((c->r[3] + 0x3u), (uint8_t)(0x6u));  /* 00794d83 MOV byte ptr [EBX + 0x3],0x6 */
    {   /* 00794d87 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x794d88u; recomp_jump(c, 0x794d6bu); return;  /* 00794d88 JMP 0x794d6b */
}
void fn_00794d8a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[2]);  /* 00794d8a MOVZX EAX,DX */
    c->r[1] = c->r[7];  /* 00794d8d MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 00794d8f MOV ESI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 00794d91 SHR ECX,0x18 */
    c->r[0] = imul2_32_f(c, c->r[0], 0x4d10u);  /* 00794d94 IMUL EAX,EAX,0x4d10 */
    c->r[6] = shr32_f(c, c->r[6], 0x8u);  /* 00794d9a SHR ESI,0x8 */
    {   /* 00794d9d AND word ptr [EBP + -0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794da2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + c->r[1] * 2u);  /* 00794da4 LEA ECX,dword ptr [ESI + ECX*0x2] */
    wr16((c->r[5] + 0xfffffffau), (uint16_t)((uint16_t)c->r[2]));  /* 00794da7 MOV word ptr [EBP + -0x6],DX */
    c->r[1] = imul2_32_f(c, c->r[1], 0x4du);  /* 00794dab IMUL ECX,ECX,0x4d */
    wr32((c->r[5] + 0xfffffff6u), (uint32_t)(c->r[7]));  /* 00794dae MOV dword ptr [EBP + -0xa],EDI */
    c->r[6] = (c->r[1] + c->r[0] + 0xecbced0cu);  /* 00794db1 LEA ESI,dword ptr [ECX + EAX*0x1 + -0x134312f4] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00794db8 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = sar32_f(c, c->r[6], 0x10u);  /* 00794dbb SAR ESI,0x10 */
    wr32((c->r[5] + 0xfffffff2u), (uint32_t)(c->r[0]));  /* 00794dbe MOV dword ptr [EBP + -0xe],EAX */
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[6]);  /* 00794dc1 MOVSX EAX,SI */
    {   /* 00794dc4 NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    {   /* 00794dc6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794dc7 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794dca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794dcb CALL 0x795318 */
        c->r[4] -= 4; wr32(c->r[4], 0x794dd0u);
        recomp_call(c, 0x795318u);
        if (c->eip != 0x794dd0u) return;
    }
    c->eip = 0x794dcbu; recomp_jump(c, 0x794dd0u); return;
}
void fn_00794dd0(X86 *RECOMP_CTX c) {
    {   /* 00794dd0 ADD ESP,0xc */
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
    {   /* 00794dd3 CMP word ptr [EBP + -0x6],0x3fff */
        uint32_t ad_ = (c->r[5] + 0xfffffffau);
        uint32_t a_ = rd16(ad_), b_ = 0x3fffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x794dd9u; recomp_jump(c, 0x794debu); return; }  /* 00794dd9 JB 0x794deb */
    c->eip = 0x794dd9u; recomp_jump(c, 0x794ddbu); return;
}
void fn_00794ddb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffe4u);  /* 00794ddb LEA EAX,dword ptr [EBP + -0x1c] */
    {   /* 00794dde INC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ddf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794de0 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794de3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794de4 CALL 0x7950f8 */
        c->r[4] -= 4; wr32(c->r[4], 0x794de9u);
        recomp_call(c, 0x7950f8u);
        if (c->eip != 0x794de9u) return;
    }
    c->eip = 0x794de4u; recomp_jump(c, 0x794de9u); return;
}
void fn_00794de9(X86 *RECOMP_CTX c) {
    {   /* 00794de9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00794dea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00794deb TEST byte ptr [EBP + 0x18],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x18u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[3], (uint16_t)((uint16_t)c->r[6]));  /* 00794def MOV word ptr [EBX],SI */
    if (c->eflags_zf) { c->eip = 0x794df2u; recomp_jump(c, 0x794e05u); return; }  /* 00794df2 JE 0x794e05 */
    c->eip = 0x794df2u; recomp_jump(c, 0x794df4u); return;
}
void fn_00794deb(X86 *RECOMP_CTX c) {
    {   /* 00794deb TEST byte ptr [EBP + 0x18],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x18u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[3], (uint16_t)((uint16_t)c->r[6]));  /* 00794def MOV word ptr [EBX],SI */
    if (c->eflags_zf) { c->eip = 0x794df2u; recomp_jump(c, 0x794e05u); return; }  /* 00794df2 JE 0x794e05 */
    c->eip = 0x794df2u; recomp_jump(c, 0x794df4u); return;
}
void fn_00794df4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 00794df4 MOV EDI,dword ptr [EBP + 0x14] */
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[6]);  /* 00794df7 MOVSX EAX,SI */
    {   /* 00794dfa ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794dfc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x794dfeu; recomp_jump(c, 0x794e08u); return; }  /* 00794dfe JG 0x794e08 */
    c->eip = 0x794dfeu; recomp_jump(c, 0x794e00u); return;
}
void fn_00794e00(X86 *RECOMP_CTX c) {
    c->eip = 0x794e00u; recomp_jump(c, 0x794cf6u); return;  /* 00794e00 JMP 0x794cf6 */
}
void fn_00794e05(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 00794e05 MOV EDI,dword ptr [EBP + 0x14] */
    {   /* 00794e08 CMP EDI,0x15 */
        uint32_t a_ = c->r[7], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x794e0bu; recomp_jump(c, 0x794e10u); return; }  /* 00794e0b JLE 0x794e10 */
    c->eip = 0x794e0bu; recomp_jump(c, 0x794e0du); return;
}
void fn_00794e08(X86 *RECOMP_CTX c) {
    {   /* 00794e08 CMP EDI,0x15 */
        uint32_t a_ = c->r[7], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x794e0bu; recomp_jump(c, 0x794e10u); return; }  /* 00794e0b JLE 0x794e10 */
    c->eip = 0x794e0bu; recomp_jump(c, 0x794e0du); return;
}
void fn_00794e0d(X86 *RECOMP_CTX c) {
    {   /* 00794e0d PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e0f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0xfffffffau)));  /* 00794e10 MOVZX ESI,word ptr [EBP + -0x6] */
    {   /* 00794e14 SUB ESI,0x3ffe */
        uint32_t a_ = c->r[6], b_ = 0x3ffeu;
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
    {   /* 00794e1a AND word ptr [EBP + -0x6],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffau);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(0x8u));  /* 00794e1f MOV dword ptr [EBP + 0x1c],0x8 */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e26 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e2a CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e2fu);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e2fu) return;
    }
    c->eip = 0x794e2au; recomp_jump(c, 0x794e2fu); return;
}
void fn_00794e10(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0xfffffffau)));  /* 00794e10 MOVZX ESI,word ptr [EBP + -0x6] */
    {   /* 00794e14 SUB ESI,0x3ffe */
        uint32_t a_ = c->r[6], b_ = 0x3ffeu;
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
    {   /* 00794e1a AND word ptr [EBP + -0x6],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffau);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(0x8u));  /* 00794e1f MOV dword ptr [EBP + 0x1c],0x8 */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e26 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e2a CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e2fu);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e2fu) return;
    }
    c->eip = 0x794e2au; recomp_jump(c, 0x794e2fu); return;
}
void fn_00794e26(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e26 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e2a CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e2fu);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e2fu) return;
    }
    c->eip = 0x794e2au; recomp_jump(c, 0x794e2fu); return;
}
void fn_00794e2f(X86 *RECOMP_CTX c) {
    {   /* 00794e2f DEC dword ptr [EBP + 0x1c] */
        uint32_t ad_ = (c->r[5] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794e32 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x794e33u; recomp_jump(c, 0x794e26u); return; }  /* 00794e33 JNE 0x794e26 */
    c->eip = 0x794e33u; recomp_jump(c, 0x794e35u); return;
}
void fn_00794e35(X86 *RECOMP_CTX c) {
    {   /* 00794e35 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x794e37u; recomp_jump(c, 0x794e50u); return; }  /* 00794e37 JGE 0x794e50 */
    c->eip = 0x794e37u; recomp_jump(c, 0x794e39u); return;
}
void fn_00794e39(X86 *RECOMP_CTX c) {
    {   /* 00794e39 NEG ESI */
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
    {   /* 00794e3b AND ESI,0xff */
        uint32_t r_ = (c->r[6] & 0xffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x794e41u; recomp_jump(c, 0x794e50u); return; }  /* 00794e41 JLE 0x794e50 */
    c->eip = 0x794e41u; recomp_jump(c, 0x794e43u); return;
}
void fn_00794e43(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e43 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e47 CALL 0x794b8b */
        c->r[4] -= 4; wr32(c->r[4], 0x794e4cu);
        recomp_call(c, 0x794b8bu);
        if (c->eip != 0x794e4cu) return;
    }
    c->eip = 0x794e47u; recomp_jump(c, 0x794e4cu); return;
}
void fn_00794e4c(X86 *RECOMP_CTX c) {
    {   /* 00794e4c DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794e4d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x794e4eu; recomp_jump(c, 0x794e43u); return; }  /* 00794e4e JNE 0x794e43 */
    c->eip = 0x794e4eu; recomp_jump(c, 0x794e50u); return;
}
void fn_00794e50(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x1u);  /* 00794e50 LEA ECX,dword ptr [EDI + 0x1] */
    c->r[0] = (c->r[3] + 0x4u);  /* 00794e53 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00794e56 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 00794e58 MOV dword ptr [EBP + 0x1c],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x794e5bu; recomp_jump(c, 0x794eadu); return; }  /* 00794e5b JLE 0x794ead */
    c->eip = 0x794e5bu; recomp_jump(c, 0x794e5du); return;
}
void fn_00794e5d(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x14u), (uint32_t)(c->r[1]));  /* 00794e5d MOV dword ptr [EBP + 0x14],ECX */
    c->r[6] = (c->r[5] + 0xfffffff0u);  /* 00794e60 LEA ESI,dword ptr [EBP + -0x10] */
    c->r[7] = (c->r[5] + 0x8u);  /* 00794e63 LEA EDI,dword ptr [EBP + 0x8] */
    movsd(c);  /* 00794e66 MOVSD */
    movsd(c);  /* 00794e67 MOVSD */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e68 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 00794e6c MOVSD */
    {   /* 00794e6d CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e72u);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e72u) return;
    }
    c->eip = 0x794e6du; recomp_jump(c, 0x794e72u); return;
}
void fn_00794e60(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0xfffffff0u);  /* 00794e60 LEA ESI,dword ptr [EBP + -0x10] */
    c->r[7] = (c->r[5] + 0x8u);  /* 00794e63 LEA EDI,dword ptr [EBP + 0x8] */
    movsd(c);  /* 00794e66 MOVSD */
    movsd(c);  /* 00794e67 MOVSD */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e68 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 00794e6c MOVSD */
    {   /* 00794e6d CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e72u);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e72u) return;
    }
    c->eip = 0x794e6du; recomp_jump(c, 0x794e72u); return;
}
void fn_00794e72(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e72 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e76 CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e7bu);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e7bu) return;
    }
    c->eip = 0x794e76u; recomp_jump(c, 0x794e7bu); return;
}
void fn_00794e7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 00794e7b LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 00794e7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e7f LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e83 CALL 0x794aff */
        c->r[4] -= 4; wr32(c->r[4], 0x794e88u);
        recomp_call(c, 0x794affu);
        if (c->eip != 0x794e88u) return;
    }
    c->eip = 0x794e83u; recomp_jump(c, 0x794e88u); return;
}
void fn_00794e88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 00794e88 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 00794e8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794e8c CALL 0x794b5d */
        c->r[4] -= 4; wr32(c->r[4], 0x794e91u);
        recomp_call(c, 0x794b5du);
        if (c->eip != 0x794e91u) return;
    }
    c->eip = 0x794e8cu; recomp_jump(c, 0x794e91u); return;
}
void fn_00794e91(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xfffffffbu))) & 0xffu);  /* 00794e91 MOV AL,byte ptr [EBP + -0x5] */
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 00794e94 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 00794e97 AND byte ptr [EBP + -0x5],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffbu);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794e9b ADD ESP,0x14 */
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
    {   /* 00794e9e ADD AL,0x30 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ea0 INC dword ptr [EBP + 0x1c] */
        uint32_t ad_ = (c->r[5] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ea3 DEC dword ptr [EBP + 0x14] */
        uint32_t ad_ = (c->r[5] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 00794ea6 MOV byte ptr [ECX],AL */
    if (!c->eflags_zf) { c->eip = 0x794ea8u; recomp_jump(c, 0x794e60u); return; }  /* 00794ea8 JNE 0x794e60 */
    c->eip = 0x794ea8u; recomp_jump(c, 0x794eaau); return;
}
void fn_00794eaa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 00794eaa MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xffffffffu))) & 0xffu);  /* 00794ead MOV CL,byte ptr [EAX + -0x1] */
    {   /* 00794eb0 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794eb1 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794eb2 CMP CL,0x35 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x35u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + 0x4u);  /* 00794eb5 LEA ECX,dword ptr [EBX + 0x4] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x794eb8u; recomp_jump(c, 0x794eeau); return; }  /* 00794eb8 JL 0x794eea */
    c->eip = 0x794eb8u; recomp_jump(c, 0x794ebau); return;
}
void fn_00794ead(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xffffffffu))) & 0xffu);  /* 00794ead MOV CL,byte ptr [EAX + -0x1] */
    {   /* 00794eb0 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794eb1 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794eb2 CMP CL,0x35 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x35u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + 0x4u);  /* 00794eb5 LEA ECX,dword ptr [EBX + 0x4] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x794eb8u; recomp_jump(c, 0x794eeau); return; }  /* 00794eb8 JL 0x794eea */
    c->eip = 0x794eb8u; recomp_jump(c, 0x794ebau); return;
}
void fn_00794eba(X86 *RECOMP_CTX c) {
    {   /* 00794eba CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x794ebcu; recomp_jump(c, 0x794ecdu); return; }  /* 00794ebc JB 0x794ecd */
    c->eip = 0x794ebcu; recomp_jump(c, 0x794ebeu); return;
}
void fn_00794ebe(X86 *RECOMP_CTX c) {
    {   /* 00794ebe CMP byte ptr [EAX],0x39 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794ec1u; recomp_jump(c, 0x794ec9u); return; }  /* 00794ec1 JNE 0x794ec9 */
    c->eip = 0x794ec1u; recomp_jump(c, 0x794ec3u); return;
}
void fn_00794ec3(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x30u));  /* 00794ec3 MOV byte ptr [EAX],0x30 */
    {   /* 00794ec6 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x794ec7u; recomp_jump(c, 0x794ebau); return;  /* 00794ec7 JMP 0x794eba */
}
void fn_00794ec9(X86 *RECOMP_CTX c) {
    {   /* 00794ec9 CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x794ecbu; recomp_jump(c, 0x794ed1u); return; }  /* 00794ecb JAE 0x794ed1 */
    c->eip = 0x794ecbu; recomp_jump(c, 0x794ecdu); return;
}
void fn_00794ecd(X86 *RECOMP_CTX c) {
    {   /* 00794ecd INC EAX */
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
    {   /* 00794ece INC word ptr [EBX] */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed1 INC byte ptr [EAX] */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed3 SUB AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed5 SUB AL,0x3 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 00794ed7 MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 00794eda MOVSX EAX,AL */
    {   /* 00794edd AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 00794ee2 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 00794ee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00794ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00794ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00794ee8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00794ee9 RET */
}
void fn_00794ed1(X86 *RECOMP_CTX c) {
    {   /* 00794ed1 INC byte ptr [EAX] */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed3 SUB AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed5 SUB AL,0x3 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 00794ed7 MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 00794eda MOVSX EAX,AL */
    {   /* 00794edd AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 00794ee2 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 00794ee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00794ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00794ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00794ee8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00794ee9 RET */
}
void fn_00794ed3(X86 *RECOMP_CTX c) {
    {   /* 00794ed3 SUB AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794ed5 SUB AL,0x3 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 00794ed7 MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 00794eda MOVSX EAX,AL */
    {   /* 00794edd AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 00794ee2 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 00794ee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00794ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00794ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00794ee8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00794ee9 RET */
}
void fn_00794ee2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 00794ee2 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 00794ee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00794ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00794ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00794ee8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00794ee9 RET */
}
void fn_00794ee5(X86 *RECOMP_CTX c) {
    {   /* 00794ee5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00794ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00794ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00794ee8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00794ee9 RET */
}
void fn_00794eea(X86 *RECOMP_CTX c) {
    {   /* 00794eea CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x794eecu; recomp_jump(c, 0x794efau); return; }  /* 00794eec JB 0x794efa */
    c->eip = 0x794eecu; recomp_jump(c, 0x794eeeu); return;
}
void fn_00794eee(X86 *RECOMP_CTX c) {
    {   /* 00794eee CMP byte ptr [EAX],0x30 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x794ef1u; recomp_jump(c, 0x794ef6u); return; }  /* 00794ef1 JNE 0x794ef6 */
    c->eip = 0x794ef1u; recomp_jump(c, 0x794ef3u); return;
}
void fn_00794ef3(X86 *RECOMP_CTX c) {
    {   /* 00794ef3 DEC EAX */
        uint32_t a_ = c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x794ef4u; recomp_jump(c, 0x794eeau); return;  /* 00794ef4 JMP 0x794eea */
}
void fn_00794ef6(X86 *RECOMP_CTX c) {
    {   /* 00794ef6 CMP EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x794ef8u; recomp_jump(c, 0x794ed3u); return; }  /* 00794ef8 JAE 0x794ed3 */
    c->eip = 0x794ef8u; recomp_jump(c, 0x794efau); return;
}
void fn_00794efa(X86 *RECOMP_CTX c) {
    {   /* 00794efa AND word ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 00794efe MOV byte ptr [EBX + 0x2],0x20 */
    wr8((c->r[3] + 0x3u), (uint8_t)(0x1u));  /* 00794f02 MOV byte ptr [EBX + 0x3],0x1 */
    wr8(c->r[1], (uint8_t)(0x30u));  /* 00794f06 MOV byte ptr [ECX],0x30 */
    {   /* 00794f09 AND byte ptr [EBX + 0x5],0x0 */
        uint32_t ad_ = (c->r[3] + 0x5u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794f0d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794f0f POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x794f10u; recomp_jump(c, 0x794ee5u); return;  /* 00794f10 JMP 0x794ee5 */
}
void fn_00794f09(X86 *RECOMP_CTX c) {
    {   /* 00794f09 AND byte ptr [EBX + 0x5],0x0 */
        uint32_t ad_ = (c->r[3] + 0x5u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00794f0d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00794f0f POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x794f10u; recomp_jump(c, 0x794ee5u); return;  /* 00794f10 JMP 0x794ee5 */
}