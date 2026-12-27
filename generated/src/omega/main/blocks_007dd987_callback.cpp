#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);

void omegaEnter(X86*,unsigned);
void fn_007dd987(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(0x7u));  /* 007dd987 MOV dword ptr [EBP + -0x2c],0x7 */
    {   /* 007dd98e TEST byte ptr [EBP + -0x4],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0x10u));  /* 007dd992 MOV dword ptr [EBP + -0xc],0x10 */
    if (c->eflags_zf) { c->eip = 0x7dd999u; recomp_jump(c, 0x7dd9f8u); return; }  /* 007dd999 JE 0x7dd9f8 */
    c->eip = 0x7dd999u; recomp_jump(c, 0x7dd99bu); return;
}
void fn_007dd98e(X86 *RECOMP_CTX c) {
    {   /* 007dd98e TEST byte ptr [EBP + -0x4],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0x10u));  /* 007dd992 MOV dword ptr [EBP + -0xc],0x10 */
    if (c->eflags_zf) { c->eip = 0x7dd999u; recomp_jump(c, 0x7dd9f8u); return; }  /* 007dd999 JE 0x7dd9f8 */
    c->eip = 0x7dd999u; recomp_jump(c, 0x7dd99bu); return;
}
void fn_007dd99b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xffffffd4u))) & 0xffu);  /* 007dd99b MOV AL,byte ptr [EBP + -0x2c] */
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0x30u));  /* 007dd99e MOV byte ptr [EBP + -0x16],0x30 */
    {   /* 007dd9a2 ADD AL,0x51 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x51u;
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
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x2u));  /* 007dd9a4 MOV dword ptr [EBP + -0x1c],0x2 */
    wr8((c->r[5] + 0xffffffebu), (uint8_t)((uint8_t)c->r[0]));  /* 007dd9ab MOV byte ptr [EBP + -0x15],AL */
    c->eip = 0x7dd9aeu; recomp_jump(c, 0x7dd9f8u); return;  /* 007dd9ae JMP 0x7dd9f8 */
}
void fn_007dd9b0(X86 *RECOMP_CTX c) {
    {   /* 007dd9b0 TEST byte ptr [EBP + -0x4],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0x8u));  /* 007dd9b4 MOV dword ptr [EBP + -0xc],0x8 */
    if (c->eflags_zf) { c->eip = 0x7dd9bbu; recomp_jump(c, 0x7dd9f8u); return; }  /* 007dd9bb JE 0x7dd9f8 */
    c->eip = 0x7dd9bbu; recomp_jump(c, 0x7dd9bdu); return;
}
void fn_007dd9bd(X86 *RECOMP_CTX c) {
    {   /* 007dd9bd OR byte ptr [EBP + -0x3],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffffdu);
        uint32_t r_ = (rd8(ad_) | 0x2u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd9c1u; recomp_jump(c, 0x7dd9f8u); return;  /* 007dd9c1 JMP 0x7dd9f8 */
}
void fn_007dd9c3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd9c3 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd9c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd9c7 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd9ccu);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd9ccu) return;
    }
    c->eip = 0x7dd9c7u; recomp_jump(c, 0x7dd9ccu); return;
}
void fn_007dd9cc(X86 *RECOMP_CTX c) {
    {   /* 007dd9cc TEST byte ptr [EBP + -0x4],0x20 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd9d0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x7dd9d1u; recomp_jump(c, 0x7dd9dcu); return; }  /* 007dd9d1 JE 0x7dd9dc */
    c->eip = 0x7dd9d1u; recomp_jump(c, 0x7dd9d3u); return;
}
void fn_007dd9d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + 0xffffffecu))) & 0xffffu);  /* 007dd9d3 MOV CX,word ptr [EBP + -0x14] */
    wr16(c->r[0], (uint16_t)((uint16_t)c->r[1]));  /* 007dd9d7 MOV word ptr [EAX],CX */
    c->eip = 0x7dd9dau; recomp_jump(c, 0x7dd9e1u); return;  /* 007dd9da JMP 0x7dd9e1 */
}
void fn_007dd9dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffecu));  /* 007dd9dc MOV ECX,dword ptr [EBP + -0x14] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007dd9df MOV dword ptr [EAX],ECX */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(0x1u));  /* 007dd9e1 MOV dword ptr [EBP + -0x28],0x1 */
    c->eip = 0x7dd9e8u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd9e8 JMP 0x7ddbfa */
}
void fn_007dd9e1(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(0x1u));  /* 007dd9e1 MOV dword ptr [EBP + -0x28],0x1 */
    c->eip = 0x7dd9e8u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd9e8 JMP 0x7ddbfa */
}
void fn_007dd9ed(X86 *RECOMP_CTX c) {
    {   /* 007dd9ed OR dword ptr [EBP + -0x4],0x40 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x40u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0xau));  /* 007dd9f1 MOV dword ptr [EBP + -0xc],0xa */
    {   /* 007dd9f8 TEST byte ptr [EBP + -0x3],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dda0au); return; }  /* 007dd9fc JE 0x7dda0a */
    c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dd9feu); return;
}
void fn_007dd9f1(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0xau));  /* 007dd9f1 MOV dword ptr [EBP + -0xc],0xa */
    {   /* 007dd9f8 TEST byte ptr [EBP + -0x3],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dda0au); return; }  /* 007dd9fc JE 0x7dda0a */
    c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dd9feu); return;
}
void fn_007dd9f8(X86 *RECOMP_CTX c) {
    {   /* 007dd9f8 TEST byte ptr [EBP + -0x3],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dda0au); return; }  /* 007dd9fc JE 0x7dda0a */
    c->eip = 0x7dd9fcu; recomp_jump(c, 0x7dd9feu); return;
}
void fn_007dd9fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd9fe LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dda01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dda02 CALL 0x7ddcb8 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dda07u);
        recomp_call(c, 0x7ddcb8u);
        if (c->eip != 0x7dda07u) return;
    }
    c->eip = 0x7dda02u; recomp_jump(c, 0x7dda07u); return;
}
void fn_007dda07(X86 *RECOMP_CTX c) {
    {   /* 007dda07 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x7dda08u; recomp_jump(c, 0x7dda4bu); return;  /* 007dda08 JMP 0x7dda4b */
}
void fn_007dda0a(X86 *RECOMP_CTX c) {
    {   /* 007dda0a TEST byte ptr [EBP + -0x4],0x20 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dda0eu; recomp_jump(c, 0x7dda31u); return; }  /* 007dda0e JE 0x7dda31 */
    c->eip = 0x7dda0eu; recomp_jump(c, 0x7dda10u); return;
}
void fn_007dda10(X86 *RECOMP_CTX c) {
    {   /* 007dda10 TEST byte ptr [EBP + -0x4],0x40 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 007dda14 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dda17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x7dda18u; recomp_jump(c, 0x7dda26u); return; }  /* 007dda18 JE 0x7dda26 */
    c->eip = 0x7dda18u; recomp_jump(c, 0x7dda1au); return;
}
void fn_007dda1a(X86 *RECOMP_CTX c) {
    {   /* 007dda1a CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dda1fu);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dda1fu) return;
    }
    c->eip = 0x7dda1au; recomp_jump(c, 0x7dda1fu); return;
}
void fn_007dda1f(X86 *RECOMP_CTX c) {
    {   /* 007dda1f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 007dda20 MOVSX EAX,AX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 007dda23 CDQ */
    c->eip = 0x7dda24u; recomp_jump(c, 0x7dda4bu); return;  /* 007dda24 JMP 0x7dda4b */
}
void fn_007dda23(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 007dda23 CDQ */
    c->eip = 0x7dda24u; recomp_jump(c, 0x7dda4bu); return;  /* 007dda24 JMP 0x7dda4b */
}
void fn_007dda26(X86 *RECOMP_CTX c) {
    {   /* 007dda26 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dda2bu);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dda2bu) return;
    }
    c->eip = 0x7dda26u; recomp_jump(c, 0x7dda2bu); return;
}
void fn_007dda2b(X86 *RECOMP_CTX c) {
    {   /* 007dda2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 007dda2c MOVZX EAX,AX */
    c->eip = 0x7dda2fu; recomp_jump(c, 0x7dda23u); return;  /* 007dda2f JMP 0x7dda23 */
}
void fn_007dda31(X86 *RECOMP_CTX c) {
    {   /* 007dda31 TEST byte ptr [EBP + -0x4],0x40 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 007dda35 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dda38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x7dda39u; recomp_jump(c, 0x7dda43u); return; }  /* 007dda39 JE 0x7dda43 */
    c->eip = 0x7dda39u; recomp_jump(c, 0x7dda3bu); return;
}
void fn_007dda3b(X86 *RECOMP_CTX c) {
    {   /* 007dda3b CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dda40u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dda40u) return;
    }
    c->eip = 0x7dda3bu; recomp_jump(c, 0x7dda40u); return;
}
void fn_007dda40(X86 *RECOMP_CTX c) {
    {   /* 007dda40 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x7dda41u; recomp_jump(c, 0x7dda23u); return;  /* 007dda41 JMP 0x7dda23 */
}
void fn_007dda43(X86 *RECOMP_CTX c) {
    {   /* 007dda43 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dda48u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dda48u) return;
    }
    c->eip = 0x7dda43u; recomp_jump(c, 0x7dda48u); return;
}
void fn_007dda48(X86 *RECOMP_CTX c) {
    {   /* 007dda48 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dda49 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dda4b TEST byte ptr [EBP + -0x4],0x40 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dda4fu; recomp_jump(c, 0x7dda6cu); return; }  /* 007dda4f JE 0x7dda6c */
    c->eip = 0x7dda4fu; recomp_jump(c, 0x7dda51u); return;
}
void fn_007dda4b(X86 *RECOMP_CTX c) {
    {   /* 007dda4b TEST byte ptr [EBP + -0x4],0x40 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dda4fu; recomp_jump(c, 0x7dda6cu); return; }  /* 007dda4f JE 0x7dda6c */
    c->eip = 0x7dda4fu; recomp_jump(c, 0x7dda51u); return;
}
void fn_007dda51(X86 *RECOMP_CTX c) {
    {   /* 007dda51 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7dda53u; recomp_jump(c, 0x7dda6cu); return; }  /* 007dda53 JG 0x7dda6c */
    c->eip = 0x7dda53u; recomp_jump(c, 0x7dda55u); return;
}
void fn_007dda55(X86 *RECOMP_CTX c) {
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7dda55u; recomp_jump(c, 0x7dda5bu); return; }  /* 007dda55 JL 0x7dda5b */
    c->eip = 0x7dda55u; recomp_jump(c, 0x7dda57u); return;
}
void fn_007dda57(X86 *RECOMP_CTX c) {
    {   /* 007dda57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7dda59u; recomp_jump(c, 0x7dda6cu); return; }  /* 007dda59 JAE 0x7dda6c */
    c->eip = 0x7dda59u; recomp_jump(c, 0x7dda5bu); return;
}
void fn_007dda5b(X86 *RECOMP_CTX c) {
    {   /* 007dda5b NEG EAX */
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
    {   /* 007dda5d ADC EDX,0x0 */
        uint32_t a_ = c->r[2], b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ + b_ + c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 007dda60 MOV ESI,EAX */
    {   /* 007dda62 NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dda64 OR byte ptr [EBP + -0x3],0x1 */
        uint32_t ad_ = (c->r[5] + 0xfffffffdu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 007dda68 MOV EDI,EDX */
    c->eip = 0x7dda6au; recomp_jump(c, 0x7dda70u); return;  /* 007dda6a JMP 0x7dda70 */
}
void fn_007dda6c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007dda6c MOV ESI,EAX */
    c->r[7] = c->r[2];  /* 007dda6e MOV EDI,EDX */
    {   /* 007dda70 TEST byte ptr [EBP + -0x3],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dda74u; recomp_jump(c, 0x7dda79u); return; }  /* 007dda74 JNE 0x7dda79 */
    c->eip = 0x7dda74u; recomp_jump(c, 0x7dda76u); return;
}
void fn_007dda70(X86 *RECOMP_CTX c) {
    {   /* 007dda70 TEST byte ptr [EBP + -0x3],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dda74u; recomp_jump(c, 0x7dda79u); return; }  /* 007dda74 JNE 0x7dda79 */
    c->eip = 0x7dda74u; recomp_jump(c, 0x7dda76u); return;
}
void fn_007dda76(X86 *RECOMP_CTX c) {
    {   /* 007dda76 AND EDI,0x0 */
        uint32_t r_ = (c->r[7] & 0x0u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dda79 CMP dword ptr [EBP + -0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dda7du; recomp_jump(c, 0x7dda88u); return; }  /* 007dda7d JGE 0x7dda88 */
    c->eip = 0x7dda7du; recomp_jump(c, 0x7dda7fu); return;
}
void fn_007dda79(X86 *RECOMP_CTX c) {
    {   /* 007dda79 CMP dword ptr [EBP + -0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dda7du; recomp_jump(c, 0x7dda88u); return; }  /* 007dda7d JGE 0x7dda88 */
    c->eip = 0x7dda7du; recomp_jump(c, 0x7dda7fu); return;
}
void fn_007dda7f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x1u));  /* 007dda7f MOV dword ptr [EBP + -0x10],0x1 */
    c->eip = 0x7dda86u; recomp_jump(c, 0x7dda8cu); return;  /* 007dda86 JMP 0x7dda8c */
}
void fn_007dda88(X86 *RECOMP_CTX c) {
    {   /* 007dda88 AND dword ptr [EBP + -0x4],0xfffffff7 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0xfffffff7u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 007dda8c MOV EAX,ESI */
    {   /* 007dda8e OR EAX,EDI */
        uint32_t r_ = (c->r[0] | c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dda90u; recomp_jump(c, 0x7dda96u); return; }  /* 007dda90 JNE 0x7dda96 */
    c->eip = 0x7dda90u; recomp_jump(c, 0x7dda92u); return;
}
void fn_007dda8c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007dda8c MOV EAX,ESI */
    {   /* 007dda8e OR EAX,EDI */
        uint32_t r_ = (c->r[0] | c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dda90u; recomp_jump(c, 0x7dda96u); return; }  /* 007dda90 JNE 0x7dda96 */
    c->eip = 0x7dda90u; recomp_jump(c, 0x7dda92u); return;
}
void fn_007dda92(X86 *RECOMP_CTX c) {
    {   /* 007dda92 AND dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xffffffb7u);  /* 007dda96 LEA EAX,dword ptr [EBP + -0x49] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 007dda99 MOV dword ptr [EBP + -0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff0u));  /* 007dda9c MOV EAX,dword ptr [EBP + -0x10] */
    {   /* 007dda9f DEC dword ptr [EBP + -0x10] */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    {   /* 007ddaa2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaacu); return; }  /* 007ddaa4 JG 0x7ddaac */
    c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaa6u); return;
}
void fn_007dda96(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffb7u);  /* 007dda96 LEA EAX,dword ptr [EBP + -0x49] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 007dda99 MOV dword ptr [EBP + -0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff0u));  /* 007dda9c MOV EAX,dword ptr [EBP + -0x10] */
    {   /* 007dda9f DEC dword ptr [EBP + -0x10] */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    {   /* 007ddaa2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaacu); return; }  /* 007ddaa4 JG 0x7ddaac */
    c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaa6u); return;
}
void fn_007dda9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff0u));  /* 007dda9c MOV EAX,dword ptr [EBP + -0x10] */
    {   /* 007dda9f DEC dword ptr [EBP + -0x10] */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    {   /* 007ddaa2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaacu); return; }  /* 007ddaa4 JG 0x7ddaac */
    c->eip = 0x7ddaa4u; recomp_jump(c, 0x7ddaa6u); return;
}
void fn_007ddaa6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007ddaa6 MOV EAX,ESI */
    {   /* 007ddaa8 OR EAX,EDI */
        uint32_t r_ = (c->r[0] | c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddaaau; recomp_jump(c, 0x7ddae7u); return; }  /* 007ddaaa JE 0x7ddae7 */
    c->eip = 0x7ddaaau; recomp_jump(c, 0x7ddaacu); return;
}
void fn_007ddaac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 007ddaac MOV EAX,dword ptr [EBP + -0xc] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 007ddaaf CDQ */
    {   /* 007ddab0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddab1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddab2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddab3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffc0u), (uint32_t)(c->r[0]));  /* 007ddab4 MOV dword ptr [EBP + -0x40],EAX */
    wr32((c->r[5] + 0xffffffc4u), (uint32_t)(c->r[2]));  /* 007ddab7 MOV dword ptr [EBP + -0x3c],EDX */
    {   /* 007ddaba CALL 0x7d7840 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddabfu);
        recomp_call(c, 0x7d7840u);
        if (c->eip != 0x7ddabfu) return;
    }
    c->eip = 0x7ddabau; recomp_jump(c, 0x7ddabfu); return;
}
void fn_007ddabf(X86 *RECOMP_CTX c) {
    {   /* 007ddabf PUSH dword ptr [EBP + -0x3c] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffc4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 007ddac2 MOV EBX,EAX */
    {   /* 007ddac4 ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ddac7 PUSH dword ptr [EBP + -0x40] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffc0u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddaca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddacb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddacc CALL 0x7c9380 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddad1u);
        recomp_call(c, 0x7c9380u);
        if (c->eip != 0x7ddad1u) return;
    }
    c->eip = 0x7ddaccu; recomp_jump(c, 0x7ddad1u); return;
}
void fn_007ddad1(X86 *RECOMP_CTX c) {
    {   /* 007ddad1 CMP EBX,0x39 */
        uint32_t a_ = c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 007ddad4 MOV ESI,EAX */
    c->r[7] = c->r[2];  /* 007ddad6 MOV EDI,EDX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ddad8u; recomp_jump(c, 0x7ddaddu); return; }  /* 007ddad8 JLE 0x7ddadd */
    c->eip = 0x7ddad8u; recomp_jump(c, 0x7ddadau); return;
}
void fn_007ddada(X86 *RECOMP_CTX c) {
    {   /* 007ddada ADD EBX,dword ptr [EBP + -0x2c] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[5] + 0xffffffd4u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 007ddadd MOV EAX,dword ptr [EBP + -0x8] */
    {   /* 007ddae0 DEC dword ptr [EBP + -0x8] */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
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
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 007ddae3 MOV byte ptr [EAX],BL */
    c->eip = 0x7ddae5u; recomp_jump(c, 0x7dda9cu); return;  /* 007ddae5 JMP 0x7dda9c */
}
void fn_007ddadd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 007ddadd MOV EAX,dword ptr [EBP + -0x8] */
    {   /* 007ddae0 DEC dword ptr [EBP + -0x8] */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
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
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 007ddae3 MOV byte ptr [EAX],BL */
    c->eip = 0x7ddae5u; recomp_jump(c, 0x7dda9cu); return;  /* 007ddae5 JMP 0x7dda9c */
}
void fn_007ddae7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffb7u);  /* 007ddae7 LEA EAX,dword ptr [EBP + -0x49] */
    {   /* 007ddaea SUB EAX,dword ptr [EBP + -0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xfffffff8u));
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
    {   /* 007ddaed INC dword ptr [EBP + -0x8] */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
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
    {   /* 007ddaf0 TEST byte ptr [EBP + -0x3],0x2 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffdu)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 007ddaf4 MOV dword ptr [EBP + -0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x7ddaf7u; recomp_jump(c, 0x7ddb12u); return; }  /* 007ddaf7 JE 0x7ddb12 */
    c->eip = 0x7ddaf7u; recomp_jump(c, 0x7ddaf9u); return;
}
void fn_007ddaf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff8u));  /* 007ddaf9 MOV ECX,dword ptr [EBP + -0x8] */
    {   /* 007ddafc CMP byte ptr [ECX],0x30 */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x7ddaffu; recomp_jump(c, 0x7ddb05u); return; }  /* 007ddaff JNE 0x7ddb05 */
    c->eip = 0x7ddaffu; recomp_jump(c, 0x7ddb01u); return;
}
void fn_007ddb01(X86 *RECOMP_CTX c) {
    {   /* 007ddb01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddb03u; recomp_jump(c, 0x7ddb12u); return; }  /* 007ddb03 JNE 0x7ddb12 */
    c->eip = 0x7ddb03u; recomp_jump(c, 0x7ddb05u); return;
}
void fn_007ddb05(X86 *RECOMP_CTX c) {
    {   /* 007ddb05 DEC dword ptr [EBP + -0x8] */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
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
    {   /* 007ddb08 INC EAX */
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
    c->r[1] = rd32((c->r[5] + 0xfffffff8u));  /* 007ddb09 MOV ECX,dword ptr [EBP + -0x8] */
    wr8(c->r[1], (uint8_t)(0x30u));  /* 007ddb0c MOV byte ptr [ECX],0x30 */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 007ddb0f MOV dword ptr [EBP + -0xc],EAX */
    {   /* 007ddb12 CMP dword ptr [EBP + -0x28],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddbfau); return; }  /* 007ddb16 JNE 0x7ddbfa */
    c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddb1cu); return;
}
void fn_007ddb0f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 007ddb0f MOV dword ptr [EBP + -0xc],EAX */
    {   /* 007ddb12 CMP dword ptr [EBP + -0x28],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddbfau); return; }  /* 007ddb16 JNE 0x7ddbfa */
    c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddb1cu); return;
}
void fn_007ddb12(X86 *RECOMP_CTX c) {
    {   /* 007ddb12 CMP dword ptr [EBP + -0x28],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddbfau); return; }  /* 007ddb16 JNE 0x7ddbfa */
    c->eip = 0x7ddb16u; recomp_jump(c, 0x7ddb1cu); return;
}
void fn_007ddb1c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0xfffffffcu));  /* 007ddb1c MOV EBX,dword ptr [EBP + -0x4] */
    {   /* 007ddb1f TEST BL,0x40 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddb22u; recomp_jump(c, 0x7ddb4au); return; }  /* 007ddb22 JE 0x7ddb4a */
    c->eip = 0x7ddb22u; recomp_jump(c, 0x7ddb24u); return;
}
void fn_007ddb24(X86 *RECOMP_CTX c) {
    {   /* 007ddb24 TEST BH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddb27u; recomp_jump(c, 0x7ddb2fu); return; }  /* 007ddb27 JE 0x7ddb2f */
    c->eip = 0x7ddb27u; recomp_jump(c, 0x7ddb29u); return;
}
void fn_007ddb29(X86 *RECOMP_CTX c) {
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0x2du));  /* 007ddb29 MOV byte ptr [EBP + -0x16],0x2d */
    c->eip = 0x7ddb2du; recomp_jump(c, 0x7ddb43u); return;  /* 007ddb2d JMP 0x7ddb43 */
}
void fn_007ddb2f(X86 *RECOMP_CTX c) {
    {   /* 007ddb2f TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddb32u; recomp_jump(c, 0x7ddb3au); return; }  /* 007ddb32 JE 0x7ddb3a */
    c->eip = 0x7ddb32u; recomp_jump(c, 0x7ddb34u); return;
}
void fn_007ddb34(X86 *RECOMP_CTX c) {
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0x2bu));  /* 007ddb34 MOV byte ptr [EBP + -0x16],0x2b */
    c->eip = 0x7ddb38u; recomp_jump(c, 0x7ddb43u); return;  /* 007ddb38 JMP 0x7ddb43 */
}
void fn_007ddb3a(X86 *RECOMP_CTX c) {
    {   /* 007ddb3a TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddb3du; recomp_jump(c, 0x7ddb4au); return; }  /* 007ddb3d JE 0x7ddb4a */
    c->eip = 0x7ddb3du; recomp_jump(c, 0x7ddb3fu); return;
}
void fn_007ddb3f(X86 *RECOMP_CTX c) {
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0x20u));  /* 007ddb3f MOV byte ptr [EBP + -0x16],0x20 */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x1u));  /* 007ddb43 MOV dword ptr [EBP + -0x1c],0x1 */
    c->r[6] = rd32((c->r[5] + 0xffffffe0u));  /* 007ddb4a MOV ESI,dword ptr [EBP + -0x20] */
    {   /* 007ddb4d SUB ESI,dword ptr [EBP + -0x1c] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xffffffe4u));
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
    {   /* 007ddb50 SUB ESI,dword ptr [EBP + -0xc] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xfffffff4u));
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
    {   /* 007ddb53 TEST BL,0xc */
        uint32_t r_ = ((uint8_t)c->r[3] & 0xcu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb67u); return; }  /* 007ddb56 JNE 0x7ddb67 */
    c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb58u); return;
}
void fn_007ddb43(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x1u));  /* 007ddb43 MOV dword ptr [EBP + -0x1c],0x1 */
    c->r[6] = rd32((c->r[5] + 0xffffffe0u));  /* 007ddb4a MOV ESI,dword ptr [EBP + -0x20] */
    {   /* 007ddb4d SUB ESI,dword ptr [EBP + -0x1c] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xffffffe4u));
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
    {   /* 007ddb50 SUB ESI,dword ptr [EBP + -0xc] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xfffffff4u));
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
    {   /* 007ddb53 TEST BL,0xc */
        uint32_t r_ = ((uint8_t)c->r[3] & 0xcu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb67u); return; }  /* 007ddb56 JNE 0x7ddb67 */
    c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb58u); return;
}
void fn_007ddb4a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xffffffe0u));  /* 007ddb4a MOV ESI,dword ptr [EBP + -0x20] */
    {   /* 007ddb4d SUB ESI,dword ptr [EBP + -0x1c] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xffffffe4u));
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
    {   /* 007ddb50 SUB ESI,dword ptr [EBP + -0xc] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0xfffffff4u));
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
    {   /* 007ddb53 TEST BL,0xc */
        uint32_t r_ = ((uint8_t)c->r[3] & 0xcu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb67u); return; }  /* 007ddb56 JNE 0x7ddb67 */
    c->eip = 0x7ddb56u; recomp_jump(c, 0x7ddb58u); return;
}
void fn_007ddb58(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddb58 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddb5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb5c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb5d PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb5f CALL 0x7ddc4c */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddb64u);
        recomp_call(c, 0x7ddc4cu);
        if (c->eip != 0x7ddb64u) return;
    }
    c->eip = 0x7ddb5fu; recomp_jump(c, 0x7ddb64u); return;
}
void fn_007ddb64(X86 *RECOMP_CTX c) {
    {   /* 007ddb64 ADD ESP,0xc */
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
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddb67 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddb6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffeau);  /* 007ddb6b LEA EAX,dword ptr [EBP + -0x16] */
    {   /* 007ddb6e PUSH dword ptr [EBP + -0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffe4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb72 CALL 0x7ddc78 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddb77u);
        recomp_call(c, 0x7ddc78u);
        if (c->eip != 0x7ddb77u) return;
    }
    c->eip = 0x7ddb72u; recomp_jump(c, 0x7ddb77u); return;
}
void fn_007ddb67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddb67 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddb6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffeau);  /* 007ddb6b LEA EAX,dword ptr [EBP + -0x16] */
    {   /* 007ddb6e PUSH dword ptr [EBP + -0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffe4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb72 CALL 0x7ddc78 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddb77u);
        recomp_call(c, 0x7ddc78u);
        if (c->eip != 0x7ddb77u) return;
    }
    c->eip = 0x7ddb72u; recomp_jump(c, 0x7ddb77u); return;
}
void fn_007ddb77(X86 *RECOMP_CTX c) {
    {   /* 007ddb77 ADD ESP,0xc */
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
    {   /* 007ddb7a TEST BL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddb7du; recomp_jump(c, 0x7ddb93u); return; }  /* 007ddb7d JE 0x7ddb93 */
    c->eip = 0x7ddb7du; recomp_jump(c, 0x7ddb7fu); return;
}
void fn_007ddb7f(X86 *RECOMP_CTX c) {
    {   /* 007ddb7f TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddb82u; recomp_jump(c, 0x7ddb93u); return; }  /* 007ddb82 JNE 0x7ddb93 */
    c->eip = 0x7ddb82u; recomp_jump(c, 0x7ddb84u); return;
}
void fn_007ddb84(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddb84 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddb87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb89 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddb8b CALL 0x7ddc4c */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddb90u);
        recomp_call(c, 0x7ddc4cu);
        if (c->eip != 0x7ddb90u) return;
    }
    c->eip = 0x7ddb8bu; recomp_jump(c, 0x7ddb90u); return;
}
void fn_007ddb90(X86 *RECOMP_CTX c) {
    {   /* 007ddb90 ADD ESP,0xc */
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
    {   /* 007ddb93 CMP dword ptr [EBP + -0x24],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7ddb97u; recomp_jump(c, 0x7ddbd3u); return; }  /* 007ddb97 JE 0x7ddbd3 */
    c->eip = 0x7ddb97u; recomp_jump(c, 0x7ddb99u); return;
}
void fn_007ddb93(X86 *RECOMP_CTX c) {
    {   /* 007ddb93 CMP dword ptr [EBP + -0x24],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7ddb97u; recomp_jump(c, 0x7ddbd3u); return; }  /* 007ddb97 JE 0x7ddbd3 */
    c->eip = 0x7ddb97u; recomp_jump(c, 0x7ddb99u); return;
}
void fn_007ddb99(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0xfffffff4u));  /* 007ddb99 MOV EBX,dword ptr [EBP + -0xc] */
    {   /* 007ddb9c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ddb9eu; recomp_jump(c, 0x7ddbd3u); return; }  /* 007ddb9e JLE 0x7ddbd3 */
    c->eip = 0x7ddb9eu; recomp_jump(c, 0x7ddba0u); return;
}
void fn_007ddba0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xfffffff8u));  /* 007ddba0 MOV EDI,dword ptr [EBP + -0x8] */
    {   /* 007ddba3 DEC EBX */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[7])) & 0xffffu);  /* 007ddba4 MOV AX,word ptr [EDI] */
    {   /* 007ddba7 INC EDI */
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
    {   /* 007ddba8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffc8u);  /* 007ddba9 LEA EAX,dword ptr [EBP + -0x38] */
    {   /* 007ddbac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbad INC EDI */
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
    {   /* 007ddbae CALL 0x7d777d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddbb3u);
        recomp_call(c, 0x7d777du);
        if (c->eip != 0x7ddbb3u) return;
    }
    c->eip = 0x7ddbaeu; recomp_jump(c, 0x7ddbb3u); return;
}
void fn_007ddba4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[7])) & 0xffffu);  /* 007ddba4 MOV AX,word ptr [EDI] */
    {   /* 007ddba7 INC EDI */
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
    {   /* 007ddba8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffc8u);  /* 007ddba9 LEA EAX,dword ptr [EBP + -0x38] */
    {   /* 007ddbac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbad INC EDI */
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
    {   /* 007ddbae CALL 0x7d777d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddbb3u);
        recomp_call(c, 0x7d777du);
        if (c->eip != 0x7ddbb3u) return;
    }
    c->eip = 0x7ddbaeu; recomp_jump(c, 0x7ddbb3u); return;
}
void fn_007ddbb3(X86 *RECOMP_CTX c) {
    {   /* 007ddbb3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007ddbb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ddbb6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ddbb7u; recomp_jump(c, 0x7ddbe5u); return; }  /* 007ddbb7 JLE 0x7ddbe5 */
    c->eip = 0x7ddbb7u; recomp_jump(c, 0x7ddbb9u); return;
}
void fn_007ddbb9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffecu);  /* 007ddbb9 LEA ECX,dword ptr [EBP + -0x14] */
    {   /* 007ddbbc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffc8u);  /* 007ddbbe LEA EAX,dword ptr [EBP + -0x38] */
    {   /* 007ddbc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbc2 CALL 0x7ddc78 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddbc7u);
        recomp_call(c, 0x7ddc78u);
        if (c->eip != 0x7ddbc7u) return;
    }
    c->eip = 0x7ddbc2u; recomp_jump(c, 0x7ddbc7u); return;
}
void fn_007ddbc7(X86 *RECOMP_CTX c) {
    {   /* 007ddbc7 ADD ESP,0xc */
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
    c->r[0] = c->r[3];  /* 007ddbca MOV EAX,EBX */
    {   /* 007ddbcc DEC EBX */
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
    {   /* 007ddbcd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddbcfu; recomp_jump(c, 0x7ddba4u); return; }  /* 007ddbcf JNE 0x7ddba4 */
    c->eip = 0x7ddbcfu; recomp_jump(c, 0x7ddbd1u); return;
}
void fn_007ddbd1(X86 *RECOMP_CTX c) {
    c->eip = 0x7ddbd1u; recomp_jump(c, 0x7ddbe5u); return;  /* 007ddbd1 JMP 0x7ddbe5 */
}
void fn_007ddbd3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddbd3 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddbd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbd7 PUSH dword ptr [EBP + -0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbda PUSH dword ptr [EBP + -0x8] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbdd CALL 0x7ddc78 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddbe2u);
        recomp_call(c, 0x7ddc78u);
        if (c->eip != 0x7ddbe2u) return;
    }
    c->eip = 0x7ddbddu; recomp_jump(c, 0x7ddbe2u); return;
}
void fn_007ddbe2(X86 *RECOMP_CTX c) {
    {   /* 007ddbe2 ADD ESP,0xc */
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
    {   /* 007ddbe5 TEST byte ptr [EBP + -0x4],0x4 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddbe9u; recomp_jump(c, 0x7ddbfau); return; }  /* 007ddbe9 JE 0x7ddbfa */
    c->eip = 0x7ddbe9u; recomp_jump(c, 0x7ddbebu); return;
}
void fn_007ddbe5(X86 *RECOMP_CTX c) {
    {   /* 007ddbe5 TEST byte ptr [EBP + -0x4],0x4 */
        uint32_t r_ = (rd8((c->r[5] + 0xfffffffcu)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddbe9u; recomp_jump(c, 0x7ddbfau); return; }  /* 007ddbe9 JE 0x7ddbfa */
    c->eip = 0x7ddbe9u; recomp_jump(c, 0x7ddbebu); return;
}
void fn_007ddbeb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007ddbeb LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddbee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbf0 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddbf2 CALL 0x7ddc4c */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddbf7u);
        recomp_call(c, 0x7ddc4cu);
        if (c->eip != 0x7ddbf7u) return;
    }
    c->eip = 0x7ddbf2u; recomp_jump(c, 0x7ddbf7u); return;
}
void fn_007ddbf7(X86 *RECOMP_CTX c) {
    {   /* 007ddbf7 ADD ESP,0xc */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ddbfa MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007ddbfd INC dword ptr [EBP + 0x8] */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007ddc00 MOV BL,byte ptr [EAX] */
    {   /* 007ddc02 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddc04u; recomp_jump(c, 0x7dd535u); return; }  /* 007ddc04 JNE 0x7dd535 */
    c->eip = 0x7ddc04u; recomp_jump(c, 0x7ddc0au); return;
}
void fn_007ddbfa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007ddbfa MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007ddbfd INC dword ptr [EBP + 0x8] */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007ddc00 MOV BL,byte ptr [EAX] */
    {   /* 007ddc02 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7ddc04u; recomp_jump(c, 0x7dd535u); return; }  /* 007ddc04 JNE 0x7dd535 */
    c->eip = 0x7ddc04u; recomp_jump(c, 0x7ddc0au); return;
}
void fn_007ddc0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffecu));  /* 007ddc0a MOV EAX,dword ptr [EBP + -0x14] */
    {   /* 007ddc0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ddc0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ddc0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007ddc10 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddc11 RET */
}
void fn_007ddc32(X86 *RECOMP_CTX c) {
    {   /* 007ddc32 PUSH dword ptr [ESP + 0x4] */
        uint32_t v_ = rd32((c->r[4] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc36 CALL 0x7de17d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddc3bu);
        recomp_call(c, 0x7de17du);
        if (c->eip != 0x7ddc3bu) return;
    }
    c->eip = 0x7ddc36u; recomp_jump(c, 0x7ddc3bu); return;
}
void fn_007ddc3b(X86 *RECOMP_CTX c) {
    {   /* 007ddc3b CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007ddc3e MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 007ddc42 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x7ddc43u; recomp_jump(c, 0x7ddc49u); return; }  /* 007ddc43 JNE 0x7ddc49 */
    c->eip = 0x7ddc43u; recomp_jump(c, 0x7ddc45u); return;
}
void fn_007ddc45(X86 *RECOMP_CTX c) {
    {   /* 007ddc45 OR dword ptr [EAX],0xffffffff */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddc48 RET */
}
void fn_007ddc49(X86 *RECOMP_CTX c) {
    {   /* 007ddc49 INC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddc4b RET */
}
void fn_007ddc4c(X86 *RECOMP_CTX c) {
    {   /* 007ddc4c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 007ddc4e MOV EDI,dword ptr [ESP + 0x10] */
    c->r[0] = c->r[7];  /* 007ddc52 MOV EAX,EDI */
    {   /* 007ddc54 DEC EDI */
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
    {   /* 007ddc55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ddc57u; recomp_jump(c, 0x7ddc75u); return; }  /* 007ddc57 JLE 0x7ddc75 */
    c->eip = 0x7ddc57u; recomp_jump(c, 0x7ddc59u); return;
}
void fn_007ddc59(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007ddc59 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007ddc5d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc5e PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc62 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddc67u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7ddc67u) return;
    }
    c->eip = 0x7ddc62u; recomp_jump(c, 0x7ddc67u); return;
}
void fn_007ddc5d(X86 *RECOMP_CTX c) {
    {   /* 007ddc5d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc5e PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc62 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddc67u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7ddc67u) return;
    }
    c->eip = 0x7ddc62u; recomp_jump(c, 0x7ddc67u); return;
}
void fn_007ddc67(X86 *RECOMP_CTX c) {
    {   /* 007ddc67 CMP dword ptr [ESI],-0x1 */
        uint32_t ad_ = c->r[6];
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
    {   /* 007ddc6a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007ddc6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x7ddc6cu; recomp_jump(c, 0x7ddc75u); return; }  /* 007ddc6c JE 0x7ddc75 */
    c->eip = 0x7ddc6cu; recomp_jump(c, 0x7ddc6eu); return;
}
void fn_007ddc6e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 007ddc6e MOV EAX,EDI */
    {   /* 007ddc70 DEC EDI */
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
    {   /* 007ddc71 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7ddc73u; recomp_jump(c, 0x7ddc5du); return; }  /* 007ddc73 JG 0x7ddc5d */
    c->eip = 0x7ddc73u; recomp_jump(c, 0x7ddc75u); return;
}
void fn_007ddc75(X86 *RECOMP_CTX c) {
    {   /* 007ddc75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ddc76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddc77 RET */
}
void fn_007ddc78(X86 *RECOMP_CTX c) {
    {   /* 007ddc78 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 007ddc79 MOV EBX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[3];  /* 007ddc7d MOV EAX,EBX */
    {   /* 007ddc7f DEC EBX */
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
    {   /* 007ddc80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7ddc84u; recomp_jump(c, 0x7ddca7u); return; }  /* 007ddc84 JLE 0x7ddca7 */
    c->eip = 0x7ddc84u; recomp_jump(c, 0x7ddc86u); return;
}
void fn_007ddc86(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 007ddc86 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007ddc8a MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 007ddc8e MOVSX EAX,byte ptr [ESI] */
    {   /* 007ddc91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc93 INC ESI */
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
    {   /* 007ddc94 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddc99u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7ddc99u) return;
    }
    c->eip = 0x7ddc94u; recomp_jump(c, 0x7ddc99u); return;
}
void fn_007ddc8e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 007ddc8e MOVSX EAX,byte ptr [ESI] */
    {   /* 007ddc91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddc93 INC ESI */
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
    {   /* 007ddc94 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddc99u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7ddc99u) return;
    }
    c->eip = 0x7ddc94u; recomp_jump(c, 0x7ddc99u); return;
}
void fn_007ddc99(X86 *RECOMP_CTX c) {
    {   /* 007ddc99 CMP dword ptr [EDI],-0x1 */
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
    {   /* 007ddc9c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007ddc9d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x7ddc9eu; recomp_jump(c, 0x7ddca7u); return; }  /* 007ddc9e JE 0x7ddca7 */
    c->eip = 0x7ddc9eu; recomp_jump(c, 0x7ddca0u); return;
}
void fn_007ddca0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 007ddca0 MOV EAX,EBX */
    {   /* 007ddca2 DEC EBX */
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
    {   /* 007ddca3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7ddca5u; recomp_jump(c, 0x7ddc8eu); return; }  /* 007ddca5 JG 0x7ddc8e */
    c->eip = 0x7ddca5u; recomp_jump(c, 0x7ddca7u); return;
}
void fn_007ddca7(X86 *RECOMP_CTX c) {
    {   /* 007ddca7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ddca8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007ddca9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddcaa RET */
}
void fn_007ddcab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007ddcab MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 007ddcaf ADD dword ptr [EAX],0x4 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 007ddcb2 MOV EAX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0xfffffffcu));  /* 007ddcb4 MOV EAX,dword ptr [EAX + -0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddcb7 RET */
}
void fn_007ddcb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007ddcb8 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 007ddcbc ADD dword ptr [EAX],0x8 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[0]);  /* 007ddcbf MOV ECX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[1] + 0xfffffff8u));  /* 007ddcc1 MOV EAX,dword ptr [ECX + -0x8] */
    c->r[2] = rd32((c->r[1] + 0xfffffffcu));  /* 007ddcc4 MOV EDX,dword ptr [ECX + -0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddcc7 RET */
}
void fn_007ddcc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007ddcc8 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 007ddccc ADD dword ptr [EAX],0x4 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[0]);  /* 007ddccf MOV EAX,dword ptr [EAX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] + 0xfffffffcu))) & 0xffffu);  /* 007ddcd1 MOV AX,word ptr [EAX + -0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddcd5 RET */
}
void fn_007ddf78(X86 *RECOMP_CTX c) {
    {   /* 007ddf78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 007ddf79 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 007ddf7d CMP ESI,dword ptr [0xb78b80] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb78b80u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7ddf83u; recomp_jump(c, 0x7ddfeau); return; }  /* 007ddf83 JAE 0x7ddfea */
    c->eip = 0x7ddf83u; recomp_jump(c, 0x7ddf85u); return;
}
void fn_007ddf85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007ddf85 MOV ECX,ESI */
    c->r[0] = c->r[6];  /* 007ddf87 MOV EAX,ESI */
    c->r[1] = sar32_f(c, c->r[1], 0x5u);  /* 007ddf89 SAR ECX,0x5 */
    {   /* 007ddf8c AND EAX,0x1f */
        uint32_t r_ = (c->r[0] & 0x1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] * 4u + 0xb78a80u));  /* 007ddf8f MOV ECX,dword ptr [ECX*0x4 + 0xb78a80] */
    c->r[0] = (c->r[0] + c->r[0] * 8u);  /* 007ddf96 LEA EAX,dword ptr [EAX + EAX*0x8] */
    {   /* 007ddf99 TEST byte ptr [ECX + EAX*0x4 + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[1] + c->r[0] * 4u + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddf9eu; recomp_jump(c, 0x7ddfeau); return; }  /* 007ddf9e JE 0x7ddfea */
    c->eip = 0x7ddf9eu; recomp_jump(c, 0x7ddfa0u); return;
}
void fn_007ddfa0(X86 *RECOMP_CTX c) {
    {   /* 007ddfa0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfa1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfa2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfa3 CALL 0x7d96a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfa8u);
        recomp_call(c, 0x7d96a8u);
        if (c->eip != 0x7ddfa8u) return;
    }
    c->eip = 0x7ddfa3u; recomp_jump(c, 0x7ddfa8u); return;
}
void fn_007ddfa8(X86 *RECOMP_CTX c) {
    {   /* 007ddfa8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfaa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfad CALL 0x7d769d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfb2u);
        recomp_call(c, 0x7d769du);
        if (c->eip != 0x7ddfb2u) return;
    }
    c->eip = 0x7ddfadu; recomp_jump(c, 0x7ddfb2u); return;
}
void fn_007ddfb2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007ddfb2 MOV EDI,EAX */
    {   /* 007ddfb4 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ddfb7 ADD ESP,0x10 */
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
    {   /* 007ddfba CMP EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddfbcu; recomp_jump(c, 0x7ddfddu); return; }  /* 007ddfbc JE 0x7ddfdd */
    c->eip = 0x7ddfbcu; recomp_jump(c, 0x7ddfbeu); return;
}
void fn_007ddfbe(X86 *RECOMP_CTX c) {
    {   /* 007ddfbe PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfc2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfc3 CALL 0x7d769d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfc8u);
        recomp_call(c, 0x7d769du);
        if (c->eip != 0x7ddfc8u) return;
    }
    c->eip = 0x7ddfc3u; recomp_jump(c, 0x7ddfc8u); return;
}
void fn_007ddfc8(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007ddfc8 MOV EBX,EAX */
    {   /* 007ddfca ADD ESP,0xc */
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
    {   /* 007ddfcd CMP EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7ddfcfu; recomp_jump(c, 0x7ddfddu); return; }  /* 007ddfcf JE 0x7ddfdd */
    c->eip = 0x7ddfcfu; recomp_jump(c, 0x7ddfd1u); return;
}
void fn_007ddfd1(X86 *RECOMP_CTX c) {
    {   /* 007ddfd1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfd3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfd4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfd5 CALL 0x7d769d */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfdau);
        recomp_call(c, 0x7d769du);
        if (c->eip != 0x7ddfdau) return;
    }
    c->eip = 0x7ddfd5u; recomp_jump(c, 0x7ddfdau); return;
}
void fn_007ddfda(X86 *RECOMP_CTX c) {
    {   /* 007ddfda ADD ESP,0xc */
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
    {   /* 007ddfdd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfde CALL 0x7d9707 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfe3u);
        recomp_call(c, 0x7d9707u);
        if (c->eip != 0x7ddfe3u) return;
    }
    c->eip = 0x7ddfdeu; recomp_jump(c, 0x7ddfe3u); return;
}
void fn_007ddfdd(X86 *RECOMP_CTX c) {
    {   /* 007ddfdd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007ddfde CALL 0x7d9707 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfe3u);
        recomp_call(c, 0x7d9707u);
        if (c->eip != 0x7ddfe3u) return;
    }
    c->eip = 0x7ddfdeu; recomp_jump(c, 0x7ddfe3u); return;
}
void fn_007ddfe3(X86 *RECOMP_CTX c) {
    {   /* 007ddfe3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = c->r[3];  /* 007ddfe4 MOV EAX,EBX */
    {   /* 007ddfe6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007ddfe7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007ddfe8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007ddfe9 RET */
}
void fn_007ddfea(X86 *RECOMP_CTX c) {
    {   /* 007ddfea CALL 0x7d168e */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddfefu);
        recomp_call(c, 0x7d168eu);
        if (c->eip != 0x7ddfefu) return;
    }
    c->eip = 0x7ddfeau; recomp_jump(c, 0x7ddfefu); return;
}
void fn_007ddfef(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x9u));  /* 007ddfef MOV dword ptr [EAX],0x9 */
    {   /* 007ddff5 CALL 0x7d1697 */
        c->r[4] -= 4; wr32(c->r[4], 0x7ddffau);
        recomp_call(c, 0x7d1697u);
        if (c->eip != 0x7ddffau) return;
    }
    c->eip = 0x7ddff5u; recomp_jump(c, 0x7ddffau); return;
}
void fn_007ddffa(X86 *RECOMP_CTX c) {
    {   /* 007ddffa AND dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007ddffd OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007de000 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007de001 RET */
}
void fn_007de0f1(X86 *RECOMP_CTX c) {
    {   /* 007de0f1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007de0f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0f5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0f8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0fa PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de0ff PUSH 0x7fa49c */
        uint32_t v_ = 0x7fa49cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de104 CALL dword ptr [0x7e11bc] */
        uint32_t t_ = rd32(0x7e11bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x7de10au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7de10au) return;
    }
    c->eip = 0x7de104u; recomp_jump(c, 0x7de10au); return;
}
void fn_007de10a(X86 *RECOMP_CTX c) {
    wr32(0x87dd80u, (uint32_t)(c->r[0]));  /* 007de10a MOV dword ptr [0x87dd80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007de10f RET */
}
void fn_007de110(X86 *RECOMP_CTX c) {
    {   /* 007de110 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007de112 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de113 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de114 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de116 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de117 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de119 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de11e PUSH 0x7fa4a4 */
        uint32_t v_ = 0x7fa4a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de123 CALL dword ptr [0x7e11bc] */
        uint32_t t_ = rd32(0x7e11bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x7de129u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7de129u) return;
    }
    c->eip = 0x7de123u; recomp_jump(c, 0x7de129u); return;
}
void fn_007de129(X86 *RECOMP_CTX c) {
    wr32(0x87dd84u, (uint32_t)(c->r[0]));  /* 007de129 MOV dword ptr [0x87dd84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007de12e RET */
}
void fn_007de17d(X86 *RECOMP_CTX c) {
    {   /* 007de17d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007de17e MOV EBP,ESP */
    {   /* 007de180 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x8u))) & 0xffu);  /* 007de181 MOV AL,byte ptr [EBP + 0x8] */
    {   /* 007de184 CMP dword ptr [0x87dd84],-0x2 */
        uint32_t ad_ = 0x87dd84u;
        uint32_t a_ = rd32(ad_), b_ = 0xfffffffeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xbu), (uint8_t)((uint8_t)c->r[0]));  /* 007de18b MOV byte ptr [EBP + 0xb],AL */
    if (!c->eflags_zf) { c->eip = 0x7de18eu; recomp_jump(c, 0x7de195u); return; }  /* 007de18e JNE 0x7de195 */
    c->eip = 0x7de18eu; recomp_jump(c, 0x7de190u); return;
}
void fn_007de190(X86 *RECOMP_CTX c) {
    {   /* 007de190 CALL 0x7de110 */
        c->r[4] -= 4; wr32(c->r[4], 0x7de195u);
        recomp_call(c, 0x7de110u);
        if (c->eip != 0x7de195u) return;
    }
    c->eip = 0x7de190u; recomp_jump(c, 0x7de195u); return;
}
void fn_007de195(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x87dd84u);  /* 007de195 MOV EAX,dword ptr [0x87dd84] */
    {   /* 007de19a CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7de19du; recomp_jump(c, 0x7de1bcu); return; }  /* 007de19d JE 0x7de1bc */
    c->eip = 0x7de19du; recomp_jump(c, 0x7de19fu); return;
}
void fn_007de19f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 007de19f LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 007de1a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de1a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xbu);  /* 007de1a5 LEA ECX,dword ptr [EBP + 0xb] */
    {   /* 007de1a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de1aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de1ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007de1ac CALL dword ptr [0x7e1344] */
        uint32_t t_ = rd32(0x7e1344u);
        c->r[4] -= 4; wr32(c->r[4], 0x7de1b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7de1b2u) return;
    }
    c->eip = 0x7de1acu; recomp_jump(c, 0x7de1b2u); return;
}
void fn_007de1b2(X86 *RECOMP_CTX c) {
    {   /* 007de1b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7de1b4u; recomp_jump(c, 0x7de1bcu); return; }  /* 007de1b4 JE 0x7de1bc */
    c->eip = 0x7de1b4u; recomp_jump(c, 0x7de1b6u); return;
}
void fn_007de1b6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[5] + 0xbu)));  /* 007de1b6 MOVZX EAX,byte ptr [EBP + 0xb] */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007de1ba LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007de1bb RET */
}
void fn_007de1bc(X86 *RECOMP_CTX c) {
    {   /* 007de1bc OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007de1bf LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007de1c0 RET */
}