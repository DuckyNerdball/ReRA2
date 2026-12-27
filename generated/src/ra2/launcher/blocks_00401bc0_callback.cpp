#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_00401bc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0x417168u;  /* 00401bc0 MOV ECX,0x417168 */
    c->eip = 0x401bc5u; recomp_jump(c, 0x401950u); return;  /* 00401bc5 JMP 0x401950 */
}
void fn_00401c00(X86 *RECOMP_CTX c) {
    c->r[1] = 0x417130u;  /* 00401c00 MOV ECX,0x417130 */
    c->eip = 0x401c05u; recomp_jump(c, 0x401950u); return;  /* 00401c05 JMP 0x401950 */
}
void fn_00401c40(X86 *RECOMP_CTX c) {
    c->r[1] = 0x4170f8u;  /* 00401c40 MOV ECX,0x4170f8 */
    c->eip = 0x401c45u; recomp_jump(c, 0x401950u); return;  /* 00401c45 JMP 0x401950 */
}
void fn_00401c80(X86 *RECOMP_CTX c) {
    c->r[1] = 0x4170c0u;  /* 00401c80 MOV ECX,0x4170c0 */
    c->eip = 0x401c85u; recomp_jump(c, 0x401950u); return;  /* 00401c85 JMP 0x401950 */
}
void fn_00402fa0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0x4171d4u)) & 0xffu);  /* 00402fa0 MOV AL,byte ptr [0x4171d4] */
    {   /* 00402fa5 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x402fa7u; recomp_jump(c, 0x402fcbu); return; }  /* 00402fa7 JNE 0x402fcb */
    c->eip = 0x402fa7u; recomp_jump(c, 0x402fa9u); return;
}
void fn_00402fa9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00402fa9 MOV DL,AL */
    c->r[1] = 0x4171c8u;  /* 00402fab MOV ECX,0x4171c8 */
    {   /* 00402fb0 OR DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] | 0x1u) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0x4171d4u, (uint8_t)((uint8_t)c->r[2]));  /* 00402fb3 MOV byte ptr [0x4171d4],DL */
    {   /* 00402fb9 CALL 0x4035d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x402fbeu);
        recomp_call(c, 0x4035d0u);
        if (c->eip != 0x402fbeu) return;
    }
    c->eip = 0x402fb9u; recomp_jump(c, 0x402fbeu); return;
}
void fn_00402fbe(X86 *RECOMP_CTX c) {
    {   /* 00402fbe PUSH 0x403090 */
        uint32_t v_ = 0x403090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00402fc3 CALL 0x40674c */
        c->r[4] -= 4; wr32(c->r[4], 0x402fc8u);
        recomp_call(c, 0x40674cu);
        if (c->eip != 0x402fc8u) return;
    }
    c->eip = 0x402fc3u; recomp_jump(c, 0x402fc8u); return;
}
void fn_00402fc8(X86 *RECOMP_CTX c) {
    {   /* 00402fc8 ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00402fcb MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00402fcf SUB EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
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
    if (c->eflags_zf) { c->eip = 0x402fd2u; recomp_jump(c, 0x403079u); return; }  /* 00402fd2 JE 0x403079 */
    c->eip = 0x402fd2u; recomp_jump(c, 0x402fd8u); return;
}
void fn_00402fcb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00402fcb MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00402fcf SUB EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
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
    if (c->eflags_zf) { c->eip = 0x402fd2u; recomp_jump(c, 0x403079u); return; }  /* 00402fd2 JE 0x403079 */
    c->eip = 0x402fd2u; recomp_jump(c, 0x402fd8u); return;
}
void fn_00402fd8(X86 *RECOMP_CTX c) {
    {   /* 00402fd8 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x402fd9u; recomp_jump(c, 0x40305fu); return; }  /* 00402fd9 JE 0x40305f */
    c->eip = 0x402fd9u; recomp_jump(c, 0x402fdfu); return;
}
void fn_00402fdf(X86 *RECOMP_CTX c) {
    {   /* 00402fdf SUB EAX,0x100 */
        uint32_t a_ = c->r[0], b_ = 0x100u;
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
    if (!c->eflags_zf) { c->eip = 0x402fe4u; recomp_jump(c, 0x403083u); return; }  /* 00402fe4 JNE 0x403083 */
    c->eip = 0x402fe4u; recomp_jump(c, 0x402feau); return;
}
void fn_00402fea(X86 *RECOMP_CTX c) {
    {   /* 00402fea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00402feb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00402fec MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00402ff0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x4111c4u);  /* 00402ff1 MOV EDI,dword ptr [0x4111c4] */
    {   /* 00402ff7 PUSH 0x640000 */
        uint32_t v_ = 0x640000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00402ffc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00402ffe PUSH 0x401 */
        uint32_t v_ = 0x401u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403003 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403008 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403009 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x40300bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40300bu) return;
    }
    c->eip = 0x403009u; recomp_jump(c, 0x40300bu); return;
}
void fn_0040300b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x4111b8u);  /* 0040300b MOV EBX,dword ptr [0x4111b8] */
    {   /* 00403011 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403012 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x403014u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403014u) return;
    }
    c->eip = 0x403012u; recomp_jump(c, 0x403014u); return;
}
void fn_00403014(X86 *RECOMP_CTX c) {
    {   /* 00403014 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403016 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403018 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040301d PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403022 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403023 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x403025u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403025u) return;
    }
    c->eip = 0x403023u; recomp_jump(c, 0x403025u); return;
}
void fn_00403025(X86 *RECOMP_CTX c) {
    {   /* 00403025 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403026 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x403028u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403028u) return;
    }
    c->eip = 0x403026u; recomp_jump(c, 0x403028u); return;
}
void fn_00403028(X86 *RECOMP_CTX c) {
    {   /* 00403028 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040302a PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040302c PUSH 0x404 */
        uint32_t v_ = 0x404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403031 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403036 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403037 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x403039u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403039u) return;
    }
    c->eip = 0x403037u; recomp_jump(c, 0x403039u); return;
}
void fn_00403039(X86 *RECOMP_CTX c) {
    {   /* 00403039 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040303a CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x40303cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40303cu) return;
    }
    c->eip = 0x40303au; recomp_jump(c, 0x40303cu); return;
}
void fn_0040303c(X86 *RECOMP_CTX c) {
    {   /* 0040303c PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403041 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403042 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x403044u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403044u) return;
    }
    c->eip = 0x403042u; recomp_jump(c, 0x403044u); return;
}
void fn_00403044(X86 *RECOMP_CTX c) {
    {   /* 00403044 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403045 PUSH 0x414054 */
        uint32_t v_ = 0x414054u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x4171c8u;  /* 0040304a MOV ECX,0x4171c8 */
    {   /* 0040304f CALL 0x403600 */
        c->r[4] -= 4; wr32(c->r[4], 0x403054u);
        recomp_call(c, 0x403600u);
        if (c->eip != 0x403054u) return;
    }
    c->eip = 0x40304fu; recomp_jump(c, 0x403054u); return;
}
void fn_00403054(X86 *RECOMP_CTX c) {
    {   /* 00403054 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00403055 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = 0x1u;  /* 00403056 MOV EAX,0x1 */
    {   /* 0040305b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040305c RET 0x10 */
}
void fn_0040305f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040305f MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00403063 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403064 CALL dword ptr [0x4111c0] */
        uint32_t t_ = rd32(0x4111c0u);
        c->r[4] -= 4; wr32(c->r[4], 0x40306au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40306au) return;
    }
    c->eip = 0x403064u; recomp_jump(c, 0x40306au); return;
}
void fn_0040306a(X86 *RECOMP_CTX c) {
    {   /* 0040306a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040306c CALL dword ptr [0x4111bc] */
        uint32_t t_ = rd32(0x4111bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x403072u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403072u) return;
    }
    c->eip = 0x40306cu; recomp_jump(c, 0x403072u); return;
}
void fn_00403072(X86 *RECOMP_CTX c) {
    {   /* 00403072 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403074 CALL 0x407075 */
        c->r[4] -= 4; wr32(c->r[4], 0x403079u);
        recomp_call(c, 0x407075u);
        if (c->eip != 0x403079u) return;
    }
    c->eip = 0x403074u; recomp_jump(c, 0x403079u); return;
}
void fn_00403079(X86 *RECOMP_CTX c) {
    c->r[1] = 0x4171c8u;  /* 00403079 MOV ECX,0x4171c8 */
    {   /* 0040307e CALL 0x403870 */
        c->r[4] -= 4; wr32(c->r[4], 0x403083u);
        recomp_call(c, 0x403870u);
        if (c->eip != 0x403083u) return;
    }
    c->eip = 0x40307eu; recomp_jump(c, 0x403083u); return;
}
void fn_00403083(X86 *RECOMP_CTX c) {
    {   /* 00403083 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00403085 RET 0x10 */
}
void fn_00403090(X86 *RECOMP_CTX c) {
    c->r[1] = 0x4171c8u;  /* 00403090 MOV ECX,0x4171c8 */
    c->eip = 0x403095u; recomp_jump(c, 0x4035e0u); return;  /* 00403095 JMP 0x4035e0 */
}
void fn_004035d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004035d0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 004035d2 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004035d8 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004035df RET */
}
void fn_004035e0(X86 *RECOMP_CTX c) {
    {   /* 004035e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004035e1 MOV ESI,ECX */
    {   /* 004035e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x41103cu);  /* 004035e4 MOV EDI,dword ptr [0x41103c] */
    c->r[0] = rd32(c->r[6]);  /* 004035ea MOV EAX,dword ptr [ESI] */
    {   /* 004035ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004035ed CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4035efu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4035efu) return;
    }
    c->eip = 0x4035edu; recomp_jump(c, 0x4035efu); return;
}
void fn_004035ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 004035ef MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 004035f2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004035f3 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4035f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4035f5u) return;
    }
    c->eip = 0x4035f3u; recomp_jump(c, 0x4035f5u); return;
}
void fn_004035f5(X86 *RECOMP_CTX c) {
    {   /* 004035f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004035f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004035f7 RET */
}
void fn_00403600(X86 *RECOMP_CTX c) {
    {   /* 00403600 SUB ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 00403603 MOV EAX,dword ptr [ESP + 0x5c] */
    {   /* 00403607 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403608 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403609 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040360a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040360b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040360d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040360f PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00403611 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00403615 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 00403618 MOV ECX,dword ptr [ESP + 0x74] */
    {   /* 0040361c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040361e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403620 PUSH 0x80000000 */
        uint32_t v_ = 0x80000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403625 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403626 CALL dword ptr [0x41115c] */
        uint32_t t_ = rd32(0x41115cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40362cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40362cu) return;
    }
    c->eip = 0x403626u; recomp_jump(c, 0x40362cu); return;
}
void fn_0040362c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0040362c MOV EBX,EAX */
    {   /* 0040362e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x403630u; recomp_jump(c, 0x40363eu); return; }  /* 00403630 JNE 0x40363e */
    c->eip = 0x403630u; recomp_jump(c, 0x403632u); return;
}
void fn_00403632(X86 *RECOMP_CTX c) {
    {   /* 00403632 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00403633 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00403634 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00403635 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00403637 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00403638 ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0040363b RET 0x8 */
}
void fn_0040363e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x41113cu);  /* 0040363e MOV EDI,dword ptr [0x41113c] */
    c->r[2] = (c->r[4] + 0x68u);  /* 00403644 LEA EDX,dword ptr [ESP + 0x68] */
    {   /* 00403648 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040364a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0040364b LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0040364f PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403651 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403652 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403653 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x403655u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403655u) return;
    }
    c->eip = 0x403653u; recomp_jump(c, 0x403655u); return;
}
void fn_00403655(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x68u);  /* 00403655 LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 00403659 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040365b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x44u);  /* 0040365c LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 00403660 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403662 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403663 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403664 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x403666u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403666u) return;
    }
    c->eip = 0x403664u; recomp_jump(c, 0x403666u); return;
}
void fn_00403666(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x4au))) & 0xffu);  /* 00403666 MOV CL,byte ptr [ESP + 0x4a] */
    c->r[0] = 0x1u;  /* 0040366a MOV EAX,0x1 */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040366f SHL EAX,CL */
    c->r[1] = (c->r[0] * 4u + 0x28u);  /* 00403671 LEA ECX,dword ptr [EAX*0x4 + 0x28] */
    {   /* 00403678 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403679 PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040367b CALL dword ptr [0x411098] */
        uint32_t t_ = rd32(0x411098u);
        c->r[4] -= 4; wr32(c->r[4], 0x403681u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403681u) return;
    }
    c->eip = 0x40367bu; recomp_jump(c, 0x403681u); return;
}
void fn_00403681(X86 *RECOMP_CTX c) {
    {   /* 00403681 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00403682 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00403686 CALL dword ptr [0x411090] */
        uint32_t t_ = rd32(0x411090u);
        c->r[4] -= 4; wr32(c->r[4], 0x40368cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40368cu) return;
    }
    c->eip = 0x403686u; recomp_jump(c, 0x40368cu); return;
}
void fn_0040368c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0040368c MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[6] = c->r[0];  /* 00403690 MOV ESI,EAX */
    {   /* 00403692 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 00403694 MOV dword ptr [ESI],EDX */
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 00403696 MOV EAX,dword ptr [ESP + 0x44] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0040369a MOV dword ptr [ESI + 0x4],EAX */
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 0040369d MOV ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 004036a1 MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x4cu))) & 0xffffu);  /* 004036a4 MOV DX,word ptr [ESP + 0x4c] */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[2]));  /* 004036a9 MOV word ptr [ESI + 0xc],DX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x4eu))) & 0xffffu);  /* 004036ad MOV AX,word ptr [ESP + 0x4e] */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[0]));  /* 004036b2 MOV word ptr [ESI + 0xe],AX */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 004036b6 MOV ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 004036ba MOV dword ptr [ESI + 0x10],ECX */
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 004036bd MOV EDX,dword ptr [ESP + 0x54] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 004036c1 MOV dword ptr [ESI + 0x14],EDX */
    c->r[0] = rd32((c->r[4] + 0x58u));  /* 004036c4 MOV EAX,dword ptr [ESP + 0x58] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 004036c8 MOV dword ptr [ESI + 0x18],EAX */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 004036cb MOV ECX,dword ptr [ESP + 0x5c] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 004036cf MOV dword ptr [ESI + 0x1c],ECX */
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 004036d2 MOV EDX,dword ptr [ESP + 0x60] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 004036d6 MOV dword ptr [ESI + 0x20],EDX */
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 004036d9 MOV EAX,dword ptr [ESP + 0x64] */
    c->r[1] = (c->r[4] + 0x6cu);  /* 004036dd LEA ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 004036e1 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 004036e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x52u))) & 0xffu);  /* 004036e5 MOV CL,byte ptr [ESP + 0x52] */
    c->r[2] = 0x1u;  /* 004036e9 MOV EDX,0x1 */
    c->r[5] = (c->r[6] + 0x28u);  /* 004036ee LEA EBP,dword ptr [ESI + 0x28] */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 004036f1 SHL EDX,CL */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 004036f3 SHL EDX,0x2 */
    {   /* 004036f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004036f7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004036f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004036f9 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4036fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4036fbu) return;
    }
    c->eip = 0x4036f9u; recomp_jump(c, 0x4036fbu); return;
}
void fn_004036fb(X86 *RECOMP_CTX c) {
    {   /* 004036fb PUSH 0x408 */
        uint32_t v_ = 0x408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403700 CALL 0x4060c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x403705u);
        recomp_call(c, 0x4060c0u);
        if (c->eip != 0x403705u) return;
    }
    c->eip = 0x403700u; recomp_jump(c, 0x403705u); return;
}
void fn_00403705(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00403705 MOV EDI,EAX */
    c->r[1] = 0x100u;  /* 00403707 MOV ECX,0x100 */
    c->r[0] = c->r[5];  /* 0040370c MOV EAX,EBP */
    {   /* 0040370e ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    wr16(c->r[7], (uint16_t)(0x300u));  /* 00403711 MOV word ptr [EDI],0x300 */
    wr16((c->r[7] + 0x2u), (uint16_t)((uint16_t)c->r[1]));  /* 00403716 MOV word ptr [EDI + 0x2],CX */
    c->r[5] = (c->r[7] + 0x5u);  /* 0040371a LEA EBP,dword ptr [EDI + 0x5] */
L_0040371d: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040371d MOV DL,byte ptr [EAX] */
    {   /* 0040371f INC EAX */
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
    wr8((c->r[5] + 0xffffffffu), (uint8_t)((uint8_t)c->r[2]));  /* 00403720 MOV byte ptr [EBP + -0x1],DL */
    {   /* 00403723 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00403726 MOV DL,byte ptr [EAX] */
    {   /* 00403728 INC EAX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[2]));  /* 00403729 MOV byte ptr [EBP + -0x4],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040372c MOV DL,byte ptr [EAX] */
    {   /* 0040372e INC EAX */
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
    wr8((c->r[5] + 0xfffffffdu), (uint8_t)((uint8_t)c->r[2]));  /* 0040372f MOV byte ptr [EBP + -0x3],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00403732 MOV DL,byte ptr [EAX] */
    {   /* 00403734 INC EAX */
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
    wr8((c->r[5] + 0xfffffffeu), (uint8_t)((uint8_t)c->r[2]));  /* 00403735 MOV byte ptr [EBP + -0x2],DL */
    {   /* 00403738 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040371d; }  /* 00403739 JNE 0x40371d */
    c->eip = 0x403739u; recomp_jump(c, 0x40373bu); return;
}
void fn_0040371d(X86 *RECOMP_CTX c) {
L_0040371d: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040371d MOV DL,byte ptr [EAX] */
    {   /* 0040371f INC EAX */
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
    wr8((c->r[5] + 0xffffffffu), (uint8_t)((uint8_t)c->r[2]));  /* 00403720 MOV byte ptr [EBP + -0x1],DL */
    {   /* 00403723 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00403726 MOV DL,byte ptr [EAX] */
    {   /* 00403728 INC EAX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[2]));  /* 00403729 MOV byte ptr [EBP + -0x4],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040372c MOV DL,byte ptr [EAX] */
    {   /* 0040372e INC EAX */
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
    wr8((c->r[5] + 0xfffffffdu), (uint8_t)((uint8_t)c->r[2]));  /* 0040372f MOV byte ptr [EBP + -0x3],DL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00403732 MOV DL,byte ptr [EAX] */
    {   /* 00403734 INC EAX */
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
    wr8((c->r[5] + 0xfffffffeu), (uint8_t)((uint8_t)c->r[2]));  /* 00403735 MOV byte ptr [EBP + -0x2],DL */
    {   /* 00403738 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040371d; }  /* 00403739 JNE 0x40371d */
    c->eip = 0x403739u; recomp_jump(c, 0x40373bu); return;
}
void fn_0040373b(X86 *RECOMP_CTX c) {
    {   /* 0040373b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040373c CALL dword ptr [0x41102c] */
        uint32_t t_ = rd32(0x41102cu);
        c->r[4] -= 4; wr32(c->r[4], 0x403742u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403742u) return;
    }
    c->eip = 0x40373cu; recomp_jump(c, 0x403742u); return;
}
void fn_00403742(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 00403742 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 00403746 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 00403747 MOV dword ptr [EBP + 0x4],EAX */
    {   /* 0040374a CALL 0x40611e */
        c->r[4] -= 4; wr32(c->r[4], 0x40374fu);
        recomp_call(c, 0x40611eu);
        if (c->eip != 0x40374fu) return;
    }
    c->eip = 0x40374au; recomp_jump(c, 0x40374fu); return;
}
void fn_0040374f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x22u));  /* 0040374f MOV EAX,dword ptr [ESP + 0x22] */
    c->r[1] = rd32((c->r[4] + 0x2au));  /* 00403753 MOV ECX,dword ptr [ESP + 0x2a] */
    {   /* 00403757 ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    {   /* 0040375a SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    {   /* 0040375c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040375d PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040375f CALL dword ptr [0x411098] */
        uint32_t t_ = rd32(0x411098u);
        c->r[4] -= 4; wr32(c->r[4], 0x403765u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403765u) return;
    }
    c->eip = 0x40375fu; recomp_jump(c, 0x403765u); return;
}
void fn_00403765(X86 *RECOMP_CTX c) {
    {   /* 00403765 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00403766 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0040376a CALL dword ptr [0x411090] */
        uint32_t t_ = rd32(0x411090u);
        c->r[4] -= 4; wr32(c->r[4], 0x403770u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403770u) return;
    }
    c->eip = 0x40376au; recomp_jump(c, 0x403770u); return;
}
void fn_00403770(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1eu));  /* 00403770 MOV EDX,dword ptr [ESP + 0x1e] */
    c->r[1] = (c->r[4] + 0x68u);  /* 00403774 LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 00403778 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040377a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2eu));  /* 0040377b MOV ECX,dword ptr [ESP + 0x2e] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0040377f MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00403783 SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    {   /* 00403785 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403786 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403787 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403788 CALL dword ptr [0x41113c] */
        uint32_t t_ = rd32(0x41113cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40378eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40378eu) return;
    }
    c->eip = 0x403788u; recomp_jump(c, 0x40378eu); return;
}
void fn_0040378e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x6cu));  /* 0040378e MOV EAX,dword ptr [ESP + 0x6c] */
    {   /* 00403792 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403793 CALL dword ptr [0x411208] */
        uint32_t t_ = rd32(0x411208u);
        c->r[4] -= 4; wr32(c->r[4], 0x403799u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403799u) return;
    }
    c->eip = 0x403793u; recomp_jump(c, 0x403799u); return;
}
void fn_00403799(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 00403799 MOV ECX,dword ptr [EBP + 0x4] */
    c->r[7] = c->r[0];  /* 0040379c MOV EDI,EAX */
    {   /* 0040379e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037a2 CALL dword ptr [0x411048] */
        uint32_t t_ = rd32(0x411048u);
        c->r[4] -= 4; wr32(c->r[4], 0x4037a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4037a8u) return;
    }
    c->eip = 0x4037a2u; recomp_jump(c, 0x4037a8u); return;
}
void fn_004037a8(X86 *RECOMP_CTX c) {
    {   /* 004037a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4037aau; recomp_jump(c, 0x4037b8u); return; }  /* 004037aa JNE 0x4037b8 */
    c->eip = 0x4037aau; recomp_jump(c, 0x4037acu); return;
}
void fn_004037ac(X86 *RECOMP_CTX c) {
    {   /* 004037ac POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004037ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004037ae POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004037af XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004037b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004037b2 ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004037b5 RET 0x8 */
}
void fn_004037b8(X86 *RECOMP_CTX c) {
    {   /* 004037b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037b9 CALL dword ptr [0x411038] */
        uint32_t t_ = rd32(0x411038u);
        c->r[4] -= 4; wr32(c->r[4], 0x4037bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4037bfu) return;
    }
    c->eip = 0x4037b9u; recomp_jump(c, 0x4037bfu); return;
}
void fn_004037bf(X86 *RECOMP_CTX c) {
    {   /* 004037bf CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x4037c2u; recomp_jump(c, 0x4037d0u); return; }  /* 004037c2 JNE 0x4037d0 */
    c->eip = 0x4037c2u; recomp_jump(c, 0x4037c4u); return;
}
void fn_004037c4(X86 *RECOMP_CTX c) {
    {   /* 004037c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004037c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004037c6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004037c7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004037c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004037ca ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004037cd RET 0x8 */
}
void fn_004037d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004037d0 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 004037d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 004037d8 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 004037dc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004037e0 CALL dword ptr [0x411034] */
        uint32_t t_ = rd32(0x411034u);
        c->r[4] -= 4; wr32(c->r[4], 0x4037e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4037e6u) return;
    }
    c->eip = 0x4037e0u; recomp_jump(c, 0x4037e6u); return;
}
void fn_004037e6(X86 *RECOMP_CTX c) {
    {   /* 004037e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x70u));  /* 004037e7 MOV EDI,dword ptr [ESP + 0x70] */
    {   /* 004037eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(c->r[0]));  /* 004037ec MOV dword ptr [EBP],EAX */
    {   /* 004037ef CALL dword ptr [0x41120c] */
        uint32_t t_ = rd32(0x41120cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4037f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4037f5u) return;
    }
    c->eip = 0x4037efu; recomp_jump(c, 0x4037f5u); return;
}
void fn_004037f5(X86 *RECOMP_CTX c) {
    {   /* 004037f5 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (!c->eflags_zf) { c->eip = 0x4037f9u; recomp_jump(c, 0x403807u); return; }  /* 004037f9 JNE 0x403807 */
    c->eip = 0x4037f9u; recomp_jump(c, 0x4037fbu); return;
}
void fn_004037fb(X86 *RECOMP_CTX c) {
    {   /* 004037fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004037fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004037fd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004037fe XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00403800 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00403801 ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00403804 RET 0x8 */
}
void fn_00403807(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00403807 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32(0x411128u);  /* 0040380b MOV ESI,dword ptr [0x411128] */
    {   /* 00403811 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403812 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x403814u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403814u) return;
    }
    c->eip = 0x403812u; recomp_jump(c, 0x403814u); return;
}
void fn_00403814(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00403814 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00403818 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403819 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40381bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40381bu) return;
    }
    c->eip = 0x403819u; recomp_jump(c, 0x40381bu); return;
}
void fn_0040381b(X86 *RECOMP_CTX c) {
    {   /* 0040381b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040381c CALL dword ptr [0x411158] */
        uint32_t t_ = rd32(0x411158u);
        c->r[4] -= 4; wr32(c->r[4], 0x403822u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403822u) return;
    }
    c->eip = 0x40381cu; recomp_jump(c, 0x403822u); return;
}
void fn_00403822(X86 *RECOMP_CTX c) {
    {   /* 00403822 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (!c->eflags_zf) { c->eip = 0x403826u; recomp_jump(c, 0x403834u); return; }  /* 00403826 JNE 0x403834 */
    c->eip = 0x403826u; recomp_jump(c, 0x403828u); return;
}
void fn_00403828(X86 *RECOMP_CTX c) {
    {   /* 00403828 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00403829 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040382a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040382b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040382d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040382e ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00403831 RET 0x8 */
}
void fn_00403834(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2cu);  /* 00403834 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 00403838 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403839 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040383a CALL dword ptr [0x411210] */
        uint32_t t_ = rd32(0x411210u);
        c->r[4] -= 4; wr32(c->r[4], 0x403840u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403840u) return;
    }
    c->eip = 0x40383au; recomp_jump(c, 0x403840u); return;
}
void fn_00403840(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 00403840 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 00403844 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403846 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403847 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403848 CALL dword ptr [0x4111cc] */
        uint32_t t_ = rd32(0x4111ccu);
        c->r[4] -= 4; wr32(c->r[4], 0x40384eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40384eu) return;
    }
    c->eip = 0x403848u; recomp_jump(c, 0x40384eu); return;
}
void fn_0040384e(X86 *RECOMP_CTX c) {
    {   /* 0040384e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040384f CALL dword ptr [0x4111c8] */
        uint32_t t_ = rd32(0x4111c8u);
        c->r[4] -= 4; wr32(c->r[4], 0x403855u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403855u) return;
    }
    c->eip = 0x40384fu; recomp_jump(c, 0x403855u); return;
}
void fn_00403855(X86 *RECOMP_CTX c) {
    {   /* 00403855 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00403856 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00403857 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00403858 MOV AL,0x1 */
    {   /* 0040385a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040385b ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0040385e RET 0x8 */
}
void fn_00403870(X86 *RECOMP_CTX c) {
    {   /* 00403870 SUB ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    {   /* 00403876 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00403877 MOV ESI,ECX */
    {   /* 00403879 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x40387cu; recomp_jump(c, 0x403888u); return; }  /* 0040387c JNE 0x403888 */
    c->eip = 0x40387cu; recomp_jump(c, 0x40387eu); return;
}
void fn_0040387e(X86 *RECOMP_CTX c) {
    {   /* 0040387e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00403880 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00403881 ADD ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00403887 RET */
}
void fn_00403888(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00403888 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0040388b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040388c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040388d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040388f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403891 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403892 CALL dword ptr [0x4111cc] */
        uint32_t t_ = rd32(0x4111ccu);
        c->r[4] -= 4; wr32(c->r[4], 0x403898u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403898u) return;
    }
    c->eip = 0x403892u; recomp_jump(c, 0x403898u); return;
}
void fn_00403898(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 00403898 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[1] = (c->r[4] + 0x34u);  /* 0040389b LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0040389f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038a1 CALL dword ptr [0x4111fc] */
        uint32_t t_ = rd32(0x4111fcu);
        c->r[4] -= 4; wr32(c->r[4], 0x4038a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038a7u) return;
    }
    c->eip = 0x4038a1u; recomp_jump(c, 0x4038a7u); return;
}
void fn_004038a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004038a7 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004038aa MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004038ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038b2 CALL dword ptr [0x411048] */
        uint32_t t_ = rd32(0x411048u);
        c->r[4] -= 4; wr32(c->r[4], 0x4038b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038b8u) return;
    }
    c->eip = 0x4038b2u; recomp_jump(c, 0x4038b8u); return;
}
void fn_004038b8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x411144u);  /* 004038b8 MOV EDI,dword ptr [0x411144] */
    c->r[3] = rd32(0x411200u);  /* 004038be MOV EBX,dword ptr [0x411200] */
    {   /* 004038c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4038c6u; recomp_jump(c, 0x4038edu); return; }  /* 004038c6 JNE 0x4038ed */
    c->eip = 0x4038c6u; recomp_jump(c, 0x4038c8u); return;
}
void fn_004038c8(X86 *RECOMP_CTX c) {
    {   /* 004038c8 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4038cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038cau) return;
    }
    c->eip = 0x4038c8u; recomp_jump(c, 0x4038cau); return;
}
void fn_004038ca(X86 *RECOMP_CTX c) {
    {   /* 004038ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x78u);  /* 004038cb LEA EDX,dword ptr [ESP + 0x78] */
    {   /* 004038cf PUSH 0x4140d0 */
        uint32_t v_ = 0x4140d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038d4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038d5 CALL 0x407265 */
        c->r[4] -= 4; wr32(c->r[4], 0x4038dau);
        recomp_call(c, 0x407265u);
        if (c->eip != 0x4038dau) return;
    }
    c->eip = 0x4038d5u; recomp_jump(c, 0x4038dau); return;
}
void fn_004038da(X86 *RECOMP_CTX c) {
    {   /* 004038da ADD ESP,0xc */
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
    c->r[0] = (c->r[4] + 0x74u);  /* 004038dd LEA EAX,dword ptr [ESP + 0x74] */
    {   /* 004038e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038e3 PUSH 0x4140cc */
        uint32_t v_ = 0x4140ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038eb CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4038edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038edu) return;
    }
    c->eip = 0x4038ebu; recomp_jump(c, 0x4038edu); return;
}
void fn_004038ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004038ed MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004038f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004038f2 CALL dword ptr [0x411038] */
        uint32_t t_ = rd32(0x411038u);
        c->r[4] -= 4; wr32(c->r[4], 0x4038f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038f8u) return;
    }
    c->eip = 0x4038f2u; recomp_jump(c, 0x4038f8u); return;
}
void fn_004038f8(X86 *RECOMP_CTX c) {
    {   /* 004038f8 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x4038fbu; recomp_jump(c, 0x403922u); return; }  /* 004038fb JNE 0x403922 */
    c->eip = 0x4038fbu; recomp_jump(c, 0x4038fdu); return;
}
void fn_004038fd(X86 *RECOMP_CTX c) {
    {   /* 004038fd CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4038ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4038ffu) return;
    }
    c->eip = 0x4038fdu; recomp_jump(c, 0x4038ffu); return;
}
void fn_004038ff(X86 *RECOMP_CTX c) {
    {   /* 004038ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x78u);  /* 00403900 LEA EDX,dword ptr [ESP + 0x78] */
    {   /* 00403904 PUSH 0x4140b4 */
        uint32_t v_ = 0x4140b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403909 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040390a CALL 0x407265 */
        c->r[4] -= 4; wr32(c->r[4], 0x40390fu);
        recomp_call(c, 0x407265u);
        if (c->eip != 0x40390fu) return;
    }
    c->eip = 0x40390au; recomp_jump(c, 0x40390fu); return;
}
void fn_0040390f(X86 *RECOMP_CTX c) {
    {   /* 0040390f ADD ESP,0xc */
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
    c->r[0] = (c->r[4] + 0x74u);  /* 00403912 LEA EAX,dword ptr [ESP + 0x74] */
    {   /* 00403916 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403918 PUSH 0x4140cc */
        uint32_t v_ = 0x4140ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040391d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040391e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403920 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x403922u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403922u) return;
    }
    c->eip = 0x403920u; recomp_jump(c, 0x403922u); return;
}
void fn_00403922(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00403922 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00403926 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403927 CALL dword ptr [0x411030] */
        uint32_t t_ = rd32(0x411030u);
        c->r[4] -= 4; wr32(c->r[4], 0x40392du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40392du) return;
    }
    c->eip = 0x403927u; recomp_jump(c, 0x40392du); return;
}
void fn_0040392d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0040392d MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0040392f MOV EDI,EAX */
    {   /* 00403931 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403932 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403933 CALL dword ptr [0x411050] */
        uint32_t t_ = rd32(0x411050u);
        c->r[4] -= 4; wr32(c->r[4], 0x403939u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403939u) return;
    }
    c->eip = 0x403933u; recomp_jump(c, 0x403939u); return;
}
void fn_00403939(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00403939 MOV ECX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0x1cu);  /* 0040393b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0040393f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403940 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403942 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403943 CALL dword ptr [0x41104c] */
        uint32_t t_ = rd32(0x41104cu);
        c->r[4] -= 4; wr32(c->r[4], 0x403949u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403949u) return;
    }
    c->eip = 0x403943u; recomp_jump(c, 0x403949u); return;
}
void fn_00403949(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00403949 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = (c->r[4] + 0xcu);  /* 0040394c LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 00403950 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403951 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403952 CALL dword ptr [0x411210] */
        uint32_t t_ = rd32(0x411210u);
        c->r[4] -= 4; wr32(c->r[4], 0x403958u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403958u) return;
    }
    c->eip = 0x403952u; recomp_jump(c, 0x403958u); return;
}
void fn_00403958(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00403958 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0040395c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040395e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040395f CALL dword ptr [0x411054] */
        uint32_t t_ = rd32(0x411054u);
        c->r[4] -= 4; wr32(c->r[4], 0x403965u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403965u) return;
    }
    c->eip = 0x40395fu; recomp_jump(c, 0x403965u); return;
}
void fn_00403965(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00403965 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00403969 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0040396d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00403971 PUSH 0xcc0020 */
        uint32_t v_ = 0xcc0020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403976 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00403977 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0040397b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0040397c MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 00403980 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403982 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403984 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403985 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403986 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403987 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403989 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040398b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040398c CALL dword ptr [0x411044] */
        uint32_t t_ = rd32(0x411044u);
        c->r[4] -= 4; wr32(c->r[4], 0x403992u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403992u) return;
    }
    c->eip = 0x40398cu; recomp_jump(c, 0x403992u); return;
}
void fn_00403992(X86 *RECOMP_CTX c) {
    {   /* 00403992 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403993 CALL dword ptr [0x411040] */
        uint32_t t_ = rd32(0x411040u);
        c->r[4] -= 4; wr32(c->r[4], 0x403999u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403999u) return;
    }
    c->eip = 0x403993u; recomp_jump(c, 0x403999u); return;
}
void fn_00403999(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 00403999 MOV EDX,dword ptr [ESI + 0x8] */
    c->r[1] = (c->r[4] + 0x34u);  /* 0040399c LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 004039a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004039a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004039a2 CALL dword ptr [0x411204] */
        uint32_t t_ = rd32(0x411204u);
        c->r[4] -= 4; wr32(c->r[4], 0x4039a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4039a8u) return;
    }
    c->eip = 0x4039a2u; recomp_jump(c, 0x4039a8u); return;
}
void fn_004039a8(X86 *RECOMP_CTX c) {
    {   /* 004039a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004039a9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004039aa MOV AL,0x1 */
    {   /* 004039ac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004039ad ADD ESP,0xe8 */
        uint32_t a_ = c->r[4], b_ = 0xe8u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004039b3 RET */
}
void fn_00403f90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00403f90 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00403f94 SUB ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    {   /* 00403f9a CMP EAX,0x110 */
        uint32_t a_ = c->r[0], b_ = 0x110u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00403f9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x403fa0u; recomp_jump(c, 0x404141u); return; }  /* 00403fa0 JA 0x404141 */
    c->eip = 0x403fa0u; recomp_jump(c, 0x403fa6u); return;
}
void fn_00403fa6(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x403fa6u; recomp_jump(c, 0x403ffeu); return; }  /* 00403fa6 JE 0x403ffe */
    c->eip = 0x403fa6u; recomp_jump(c, 0x403fa8u); return;
}
void fn_00403fa8(X86 *RECOMP_CTX c) {
    {   /* 00403fa8 SUB EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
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
    if (c->eflags_zf) { c->eip = 0x403fabu; recomp_jump(c, 0x403fc3u); return; }  /* 00403fab JE 0x403fc3 */
    c->eip = 0x403fabu; recomp_jump(c, 0x403fadu); return;
}
void fn_00403fad(X86 *RECOMP_CTX c) {
    {   /* 00403fad DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x403faeu; recomp_jump(c, 0x404152u); return; }  /* 00403fae JNE 0x404152 */
    c->eip = 0x403faeu; recomp_jump(c, 0x403fb4u); return;
}
void fn_00403fb4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x120u));  /* 00403fb4 MOV EAX,dword ptr [ESP + 0x120] */
    {   /* 00403fbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x403fbeu; recomp_jump(c, 0x404168u); return;  /* 00403fbe JMP 0x404168 */
}
void fn_00403fc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x4171dcu);  /* 00403fc3 MOV EAX,dword ptr [0x4171dc] */
    {   /* 00403fc8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x403fcau; recomp_jump(c, 0x403fe8u); return; }  /* 00403fca JE 0x403fe8 */
    c->eip = 0x403fcau; recomp_jump(c, 0x403fccu); return;
}
void fn_00403fcc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x120u));  /* 00403fcc MOV ECX,dword ptr [ESP + 0x120] */
    {   /* 00403fd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fd5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fd7 PUSH 0xb1 */
        uint32_t v_ = 0xb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fdc PUSH 0x3f3 */
        uint32_t v_ = 0x3f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fe1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00403fe2 CALL dword ptr [0x4111f4] */
        uint32_t t_ = rd32(0x4111f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x403fe8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x403fe8u) return;
    }
    c->eip = 0x403fe2u; recomp_jump(c, 0x403fe8u); return;
}
void fn_00403fe8(X86 *RECOMP_CTX c) {
    wr32(0x4171dcu, (uint32_t)(0x0u));  /* 00403fe8 MOV dword ptr [0x4171dc],0x0 */
    {   /* 00403ff2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00403ff4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00403ff5 ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00403ffb RET 0x10 */
}
void fn_00403ffe(X86 *RECOMP_CTX c) {
    {   /* 00403ffe PUSH 0x41417c */
        uint32_t v_ = 0x41417cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404003 PUSH 0x41418c */
        uint32_t v_ = 0x41418cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404008 CALL 0x4073b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x40400du);
        recomp_call(c, 0x4073b3u);
        if (c->eip != 0x40400du) return;
    }
    c->eip = 0x404008u; recomp_jump(c, 0x40400du); return;
}
void fn_0040400d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040400d MOV ESI,EAX */
    {   /* 0040400f ADD ESP,0x8 */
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
    {   /* 00404012 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00404014 MOV dword ptr [ESP + 0x4],ESI */
    if (!c->eflags_zf) { c->eip = 0x404018u; recomp_jump(c, 0x404029u); return; }  /* 00404018 JNE 0x404029 */
    c->eip = 0x404018u; recomp_jump(c, 0x40401au); return;
}
void fn_0040401a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x120u));  /* 0040401a MOV EDX,dword ptr [ESP + 0x120] */
    {   /* 00404021 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404023 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x404024u; recomp_jump(c, 0x404168u); return;  /* 00404024 JMP 0x404168 */
}
void fn_00404029(X86 *RECOMP_CTX c) {
    {   /* 00404029 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0040402a LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0040402e PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404033 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 00404034 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0040403c CALL 0x4065cc */
        c->r[4] -= 4; wr32(c->r[4], 0x404041u);
        recomp_call(c, 0x4065ccu);
        if (c->eip != 0x404041u) return;
    }
    c->eip = 0x40403cu; recomp_jump(c, 0x404041u); return;
}
void fn_00404041(X86 *RECOMP_CTX c) {
    {   /* 00404041 ADD ESP,0xc */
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
    {   /* 00404044 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x404046u; recomp_jump(c, 0x40411fu); return; }  /* 00404046 JE 0x40411f */
    c->eip = 0x404046u; recomp_jump(c, 0x40404cu); return;
}
void fn_0040404c(X86 *RECOMP_CTX c) {
    {   /* 0040404c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x124u));  /* 0040404d MOV EBX,dword ptr [ESP + 0x124] */
    {   /* 00404054 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0x4111f4u);  /* 00404055 MOV EBP,dword ptr [0x4111f4] */
    {   /* 0040405b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x18u);  /* 0040405c LEA EDI,dword ptr [ESP + 0x18] */
    {   /* 00404060 OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00404063 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repne_scasb(c);  /* 00404065 SCASB.REPNE */
    c->r[1] = ~c->r[1];  /* 00404067 NOT ECX */
    {   /* 00404069 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040406a CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40406du; recomp_jump(c, 0x404090u); return; }  /* 0040406d JB 0x404090 */
    c->eip = 0x40406du; recomp_jump(c, 0x40406fu); return;
}
void fn_0040405c(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x18u);  /* 0040405c LEA EDI,dword ptr [ESP + 0x18] */
    {   /* 00404060 OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00404063 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repne_scasb(c);  /* 00404065 SCASB.REPNE */
    c->r[1] = ~c->r[1];  /* 00404067 NOT ECX */
    {   /* 00404069 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040406a CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40406du; recomp_jump(c, 0x404090u); return; }  /* 0040406d JB 0x404090 */
    c->eip = 0x40406du; recomp_jump(c, 0x40406fu); return;
}
void fn_0040406f(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x18u);  /* 0040406f LEA EDI,dword ptr [ESP + 0x18] */
    {   /* 00404073 OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repne_scasb(c);  /* 00404076 SCASB.REPNE */
    c->r[1] = ~c->r[1];  /* 00404078 NOT ECX */
    {   /* 0040407a DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + c->r[1] + 0x17u))) & 0xffu);  /* 0040407b MOV AL,byte ptr [ESP + ECX*0x1 + 0x17] */
    c->r[1] = (c->r[4] + c->r[1] + 0x17u);  /* 0040407f LEA ECX,dword ptr [ESP + ECX*0x1 + 0x17] */
    {   /* 00404083 CMP AL,0xd */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x404085u; recomp_jump(c, 0x40408bu); return; }  /* 00404085 JE 0x40408b */
    c->eip = 0x404085u; recomp_jump(c, 0x404087u); return;
}
void fn_00404087(X86 *RECOMP_CTX c) {
    {   /* 00404087 CMP AL,0xa */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x404089u; recomp_jump(c, 0x404090u); return; }  /* 00404089 JNE 0x404090 */
    c->eip = 0x404089u; recomp_jump(c, 0x40408bu); return;
}
void fn_0040408b(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)(0x0u));  /* 0040408b MOV byte ptr [ECX],0x0 */
    c->eip = 0x40408eu; recomp_jump(c, 0x40405cu); return;  /* 0040408e JMP 0x40405c */
}
void fn_00404090(X86 *RECOMP_CTX c) {
    c->r[7] = 0x414188u;  /* 00404090 MOV EDI,0x414188 */
    {   /* 00404095 OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00404098 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0040409a LEA EDX,dword ptr [ESP + 0x18] */
    repne_scasb(c);  /* 0040409e SCASB.REPNE */
    c->r[1] = ~c->r[1];  /* 004040a0 NOT ECX */
    {   /* 004040a2 SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    c->r[6] = c->r[7];  /* 004040a4 MOV ESI,EDI */
    c->r[7] = c->r[2];  /* 004040a6 MOV EDI,EDX */
    c->r[2] = c->r[1];  /* 004040a8 MOV EDX,ECX */
    {   /* 004040aa OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repne_scasb(c);  /* 004040ad SCASB.REPNE */
    c->r[1] = c->r[2];  /* 004040af MOV ECX,EDX */
    {   /* 004040b1 DEC EDI */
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
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004040b2 SHR ECX,0x2 */
    rep_movsd(c);  /* 004040b5 MOVSD.REP */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004040b7 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[2];  /* 004040bb MOV ECX,EDX */
    {   /* 004040bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040bf AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004040c2 PUSH 0xb1 */
        uint32_t v_ = 0xb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040c7 PUSH 0x3f3 */
        uint32_t v_ = 0x3f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    rep_movsb(c);  /* 004040cd MOVSB.REP */
    {   /* 004040cf CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4040d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4040d1u) return;
    }
    c->eip = 0x4040cfu; recomp_jump(c, 0x4040d1u); return;
}
void fn_004040d1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 004040d1 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 004040d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040d8 PUSH 0xc2 */
        uint32_t v_ = 0xc2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040dd PUSH 0x3f3 */
        uint32_t v_ = 0x3f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040e2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040e3 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4040e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4040e5u) return;
    }
    c->eip = 0x4040e3u; recomp_jump(c, 0x4040e5u); return;
}
void fn_004040e5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 004040e5 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004040e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040ec PUSH 0xb0 */
        uint32_t v_ = 0xb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040f1 PUSH 0x3f3 */
        uint32_t v_ = 0x3f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004040f7 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4040f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4040f9u) return;
    }
    c->eip = 0x4040f7u; recomp_jump(c, 0x4040f9u); return;
}
void fn_004040f9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 004040f9 LEA EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004040fd MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00404101 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404102 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404107 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404108 CALL 0x4065cc */
        c->r[4] -= 4; wr32(c->r[4], 0x40410du);
        recomp_call(c, 0x4065ccu);
        if (c->eip != 0x40410du) return;
    }
    c->eip = 0x404108u; recomp_jump(c, 0x40410du); return;
}
void fn_0040410d(X86 *RECOMP_CTX c) {
    {   /* 0040410d ADD ESP,0xc */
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
    {   /* 00404110 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x404112u; recomp_jump(c, 0x40405cu); return; }  /* 00404112 JNE 0x40405c */
    c->eip = 0x404112u; recomp_jump(c, 0x404118u); return;
}
void fn_00404118(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00404118 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0040411c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040411d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040411e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040411f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0x4171dcu, (uint32_t)(0x1u));  /* 00404120 MOV dword ptr [0x4171dc],0x1 */
    {   /* 0040412a CALL 0x40733d */
        c->r[4] -= 4; wr32(c->r[4], 0x40412fu);
        recomp_call(c, 0x40733du);
        if (c->eip != 0x40412fu) return;
    }
    c->eip = 0x40412au; recomp_jump(c, 0x40412fu); return;
}
void fn_0040411f(X86 *RECOMP_CTX c) {
    {   /* 0040411f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0x4171dcu, (uint32_t)(0x1u));  /* 00404120 MOV dword ptr [0x4171dc],0x1 */
    {   /* 0040412a CALL 0x40733d */
        c->r[4] -= 4; wr32(c->r[4], 0x40412fu);
        recomp_call(c, 0x40733du);
        if (c->eip != 0x40412fu) return;
    }
    c->eip = 0x40412au; recomp_jump(c, 0x40412fu); return;
}
void fn_0040412f(X86 *RECOMP_CTX c) {
    {   /* 0040412f ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    c->r[0] = 0x1u;  /* 00404132 MOV EAX,0x1 */
    {   /* 00404137 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404138 ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040413e RET 0x10 */
}
void fn_00404141(X86 *RECOMP_CTX c) {
    {   /* 00404141 CMP EAX,0x111 */
        uint32_t a_ = c->r[0], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x404146u; recomp_jump(c, 0x404152u); return; }  /* 00404146 JNE 0x404152 */
    c->eip = 0x404146u; recomp_jump(c, 0x404148u); return;
}
void fn_00404148(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x128u));  /* 00404148 MOV EAX,dword ptr [ESP + 0x128] */
    {   /* 0040414f DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x404150u; recomp_jump(c, 0x40415eu); return; }  /* 00404150 JE 0x40415e */
    c->eip = 0x404150u; recomp_jump(c, 0x404152u); return;
}
void fn_00404152(X86 *RECOMP_CTX c) {
    {   /* 00404152 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00404154 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404155 ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040415b RET 0x10 */
}
void fn_0040415e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x120u));  /* 0040415e MOV ECX,dword ptr [ESP + 0x120] */
    {   /* 00404165 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404167 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404168 CALL dword ptr [0x4111f8] */
        uint32_t t_ = rd32(0x4111f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x40416eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40416eu) return;
    }
    c->eip = 0x404168u; recomp_jump(c, 0x40416eu); return;
}
void fn_00404168(X86 *RECOMP_CTX c) {
    {   /* 00404168 CALL dword ptr [0x4111f8] */
        uint32_t t_ = rd32(0x4111f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x40416eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40416eu) return;
    }
    c->eip = 0x404168u; recomp_jump(c, 0x40416eu); return;
}
void fn_0040416e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0040416e MOV EAX,0x1 */
    {   /* 00404173 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404174 ADD ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0040417a RET 0x10 */
}
void fn_00404970(X86 *RECOMP_CTX c) {
    {   /* 00404970 SUB ESP,0x1e0 */
        uint32_t a_ = c->r[4], b_ = 0x1e0u;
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
    c->r[0] = (c->r[4] + 0x4u);  /* 00404976 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0040497a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040497b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040497c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040497d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0x4111e4u);  /* 0040497e MOV EDI,dword ptr [0x4111e4] */
    {   /* 00404984 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00404986 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404988 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404989 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040498a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040498b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040498c CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x40498eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40498eu) return;
    }
    c->eip = 0x40498cu; recomp_jump(c, 0x40498eu); return;
}
void fn_0040498e(X86 *RECOMP_CTX c) {
    {   /* 0040498e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x404990u; recomp_jump(c, 0x4049c5u); return; }  /* 00404990 JE 0x4049c5 */
    c->eip = 0x404990u; recomp_jump(c, 0x404992u); return;
}
void fn_00404992(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x4111e8u);  /* 00404992 MOV EBX,dword ptr [0x4111e8] */
    c->r[5] = rd32(0x4111ecu);  /* 00404998 MOV EBP,dword ptr [0x4111ec] */
    c->r[1] = (c->r[4] + 0x14u);  /* 0040499e LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004049a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049a3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4049a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4049a5u) return;
    }
    c->eip = 0x4049a3u; recomp_jump(c, 0x4049a5u); return;
}
void fn_0040499e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0040499e LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004049a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049a3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4049a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4049a5u) return;
    }
    c->eip = 0x4049a3u; recomp_jump(c, 0x4049a5u); return;
}
void fn_004049a5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 004049a5 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 004049a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049aa CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4049acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4049acu) return;
    }
    c->eip = 0x4049aau; recomp_jump(c, 0x4049acu); return;
}
void fn_004049ac(X86 *RECOMP_CTX c) {
    {   /* 004049ac INC ESI */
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
    {   /* 004049ad CMP ESI,0x64 */
        uint32_t a_ = c->r[6], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4049b0u; recomp_jump(c, 0x4049c5u); return; }  /* 004049b0 JE 0x4049c5 */
    c->eip = 0x4049b0u; recomp_jump(c, 0x4049b2u); return;
}
void fn_004049b2(X86 *RECOMP_CTX c) {
    {   /* 004049b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 004049b8 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 004049bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049bf CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4049c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4049c1u) return;
    }
    c->eip = 0x4049bfu; recomp_jump(c, 0x4049c1u); return;
}
void fn_004049c1(X86 *RECOMP_CTX c) {
    {   /* 004049c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4049c3u; recomp_jump(c, 0x40499eu); return; }  /* 004049c3 JNE 0x40499e */
    c->eip = 0x4049c3u; recomp_jump(c, 0x4049c5u); return;
}
void fn_004049c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1f4u));  /* 004049c5 MOV ECX,dword ptr [ESP + 0x1f4] */
    c->r[0] = (c->r[1] + 0xfffffffcu);  /* 004049cc LEA EAX,dword ptr [ECX + -0x4] */
    {   /* 004049cf CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4049d2u; recomp_jump(c, 0x404b8fu); return; }  /* 004049d2 JA 0x404b8f */
    c->eip = 0x4049d2u; recomp_jump(c, 0x4049d8u); return;
}
void fn_004049d8(X86 *RECOMP_CTX c) {
    {   /* 004049d8 JMP dword ptr [EAX*0x4 + 0x404ba4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x404ba4u));
        switch (t_) {
        case 0x4049dfu: TAIL_FN(004049df); return;
        case 0x404a6fu: TAIL_FN(00404a6f); return;
        case 0x404a9cu: TAIL_FN(00404a9c); return;
        case 0x404ac7u: TAIL_FN(00404ac7); return;
        case 0x404b6du: TAIL_FN(00404b6d); return;
        default: c->eip = 0x4049d8u; recomp_jump(c, t_); return;
        }
    }
}
void fn_004049df(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xf0u);  /* 004049df LEA EDX,dword ptr [ESP + 0xf0] */
    {   /* 004049e6 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049ec PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004049f0 CALL dword ptr [0x4111e0] */
        uint32_t t_ = rd32(0x4111e0u);
        c->r[4] -= 4; wr32(c->r[4], 0x4049f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4049f6u) return;
    }
    c->eip = 0x4049f0u; recomp_jump(c, 0x4049f6u); return;
}
void fn_004049f6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xf0u);  /* 004049f6 LEA EAX,dword ptr [ESP + 0xf0] */
    {   /* 004049fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1fcu));  /* 004049ff MOV EDI,dword ptr [ESP + 0x1fc] */
    {   /* 00404a06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a08 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a0a CALL dword ptr [0x411200] */
        uint32_t t_ = rd32(0x411200u);
        c->r[4] -= 4; wr32(c->r[4], 0x404a10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404a10u) return;
    }
    c->eip = 0x404a0au; recomp_jump(c, 0x404a10u); return;
}
void fn_00404a10(X86 *RECOMP_CTX c) {
    {   /* 00404a10 PUSH 0x4142e8 */
        uint32_t v_ = 0x4142e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a15 PUSH 0x4142dc */
        uint32_t v_ = 0x4142dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a1a CALL 0x4073b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x404a1fu);
        recomp_call(c, 0x4073b3u);
        if (c->eip != 0x404a1fu) return;
    }
    c->eip = 0x404a1au; recomp_jump(c, 0x404a1fu); return;
}
void fn_00404a1f(X86 *RECOMP_CTX c) {
    {   /* 00404a1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 00404a21 MOV ESI,EAX */
    {   /* 00404a23 CALL 0x40760e */
        c->r[4] -= 4; wr32(c->r[4], 0x404a28u);
        recomp_call(c, 0x40760eu);
        if (c->eip != 0x404a28u) return;
    }
    c->eip = 0x404a23u; recomp_jump(c, 0x404a28u); return;
}
void fn_00404a28(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00404a28 LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00404a2c MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 00404a30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a31 CALL 0x4075f5 */
        c->r[4] -= 4; wr32(c->r[4], 0x404a36u);
        recomp_call(c, 0x4075f5u);
        if (c->eip != 0x404a36u) return;
    }
    c->eip = 0x404a31u; recomp_jump(c, 0x404a36u); return;
}
void fn_00404a36(X86 *RECOMP_CTX c) {
    {   /* 00404a36 ADD ESP,0x10 */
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
    {   /* 00404a39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a3a PUSH 0x4142c8 */
        uint32_t v_ = 0x4142c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a40 CALL 0x4077ac */
        c->r[4] -= 4; wr32(c->r[4], 0x404a45u);
        recomp_call(c, 0x4077acu);
        if (c->eip != 0x404a45u) return;
    }
    c->eip = 0x404a40u; recomp_jump(c, 0x404a45u); return;
}
void fn_00404a45(X86 *RECOMP_CTX c) {
    {   /* 00404a45 ADD ESP,0xc */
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
    {   /* 00404a48 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a49 PUSH 0x4142c4 */
        uint32_t v_ = 0x4142c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a4e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a4f CALL 0x4077ac */
        c->r[4] -= 4; wr32(c->r[4], 0x404a54u);
        recomp_call(c, 0x4077acu);
        if (c->eip != 0x404a54u) return;
    }
    c->eip = 0x404a4fu; recomp_jump(c, 0x404a54u); return;
}
void fn_00404a54(X86 *RECOMP_CTX c) {
    {   /* 00404a54 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a55 CALL 0x40733d */
        c->r[4] -= 4; wr32(c->r[4], 0x404a5au);
        recomp_call(c, 0x40733du);
        if (c->eip != 0x404a5au) return;
    }
    c->eip = 0x404a55u; recomp_jump(c, 0x404a5au); return;
}
void fn_00404a5a(X86 *RECOMP_CTX c) {
    {   /* 00404a5a ADD ESP,0x10 */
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
    c->r[0] = 0x4171c0u;  /* 00404a5d MOV EAX,0x4171c0 */
    {   /* 00404a62 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00404a63 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404a64 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00404a65 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00404a66 ADD ESP,0x1e0 */
        uint32_t a_ = c->r[4], b_ = 0x1e0u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00404a6c RET 0x8 */
}
void fn_00404a6f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1f8u));  /* 00404a6f MOV EDX,dword ptr [ESP + 0x1f8] */
    {   /* 00404a76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[2]);  /* 00404a78 MOV EAX,dword ptr [EDX] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 00404a7a LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 00404a7d LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00404a80 SHL EAX,0x2 */
    c->r[0] = shr32_f(c, c->r[0], 0xfu);  /* 00404a83 SHR EAX,0xf */
    {   /* 00404a86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0x4171d8u);  /* 00404a87 MOV EAX,dword ptr [0x4171d8] */
    {   /* 00404a8c PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a91 PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404a96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x404a97u; recomp_jump(c, 0x404b82u); return;  /* 00404a97 JMP 0x404b82 */
}
void fn_00404a9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1f8u));  /* 00404a9c MOV ECX,dword ptr [ESP + 0x1f8] */
    {   /* 00404aa3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00404aa4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404aa5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[2] = rd32(c->r[1]);  /* 00404aa6 MOV EDX,dword ptr [ECX] */
    wr32(0x4171e4u, (uint32_t)(0x0u));  /* 00404aa8 MOV dword ptr [0x4171e4],0x0 */
    wr32(0x4171e0u, (uint32_t)(c->r[2]));  /* 00404ab2 MOV dword ptr [0x4171e0],EDX */
    c->r[0] = 0x4171c0u;  /* 00404ab8 MOV EAX,0x4171c0 */
    {   /* 00404abd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00404abe ADD ESP,0x1e0 */
        uint32_t a_ = c->r[4], b_ = 0x1e0u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00404ac4 RET 0x8 */
}
void fn_00404ac7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1f8u));  /* 00404ac7 MOV EAX,dword ptr [ESP + 0x1f8] */
    c->r[1] = rd32(0x4171d8u);  /* 00404ace MOV ECX,dword ptr [0x4171d8] */
    c->r[6] = rd32(0x4111c4u);  /* 00404ad4 MOV ESI,dword ptr [0x4111c4] */
    {   /* 00404ada PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404adb PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404ae0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404ae1 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x404ae3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404ae3u) return;
    }
    c->eip = 0x404ae1u; recomp_jump(c, 0x404ae3u); return;
}
void fn_00404ae3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x4111d4u);  /* 00404ae3 MOV EDI,dword ptr [0x4111d4] */
    {   /* 00404ae9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404aea CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x404aecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404aecu) return;
    }
    c->eip = 0x404aeau; recomp_jump(c, 0x404aecu); return;
}
void fn_00404aec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0x4171d8u);  /* 00404aec MOV EDX,dword ptr [0x4171d8] */
    {   /* 00404af2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404af4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404af6 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404afb PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b00 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b01 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x404b03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b03u) return;
    }
    c->eip = 0x404b01u; recomp_jump(c, 0x404b03u); return;
}
void fn_00404b03(X86 *RECOMP_CTX c) {
    {   /* 00404b03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b04 CALL dword ptr [0x4111b8] */
        uint32_t t_ = rd32(0x4111b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x404b0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b0au) return;
    }
    c->eip = 0x404b04u; recomp_jump(c, 0x404b0au); return;
}
void fn_00404b0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x4171e4u);  /* 00404b0a MOV EAX,dword ptr [0x4171e4] */
    {   /* 00404b0f PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b11 INC EAX */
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
    wr32(0x4171e4u, (uint32_t)(c->r[0]));  /* 00404b12 MOV dword ptr [0x4171e4],EAX */
    c->r[0] = (c->r[4] + 0x34u);  /* 00404b17 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 00404b1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b1c PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b1e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b20 CALL dword ptr [0x4111e0] */
        uint32_t t_ = rd32(0x4111e0u);
        c->r[4] -= 4; wr32(c->r[4], 0x404b26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b26u) return;
    }
    c->eip = 0x404b20u; recomp_jump(c, 0x404b26u); return;
}
void fn_00404b26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4171e0u);  /* 00404b26 MOV ECX,dword ptr [0x4171e0] */
    c->r[2] = rd32(0x4171e4u);  /* 00404b2c MOV EDX,dword ptr [0x4171e4] */
    {   /* 00404b32 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 00404b33 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 00404b37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x78u);  /* 00404b38 LEA ECX,dword ptr [ESP + 0x78] */
    {   /* 00404b3c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b3e CALL 0x407265 */
        c->r[4] -= 4; wr32(c->r[4], 0x404b43u);
        recomp_call(c, 0x407265u);
        if (c->eip != 0x404b43u) return;
    }
    c->eip = 0x404b3eu; recomp_jump(c, 0x404b43u); return;
}
void fn_00404b43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x4171d8u);  /* 00404b43 MOV EAX,dword ptr [0x4171d8] */
    {   /* 00404b48 ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x70u);  /* 00404b4b LEA EDX,dword ptr [ESP + 0x70] */
    {   /* 00404b4f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b50 PUSH 0x3f2 */
        uint32_t v_ = 0x3f2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b56 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x404b58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b58u) return;
    }
    c->eip = 0x404b56u; recomp_jump(c, 0x404b58u); return;
}
void fn_00404b58(X86 *RECOMP_CTX c) {
    {   /* 00404b58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b59 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x404b5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b5bu) return;
    }
    c->eip = 0x404b59u; recomp_jump(c, 0x404b5bu); return;
}
void fn_00404b5b(X86 *RECOMP_CTX c) {
    {   /* 00404b5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00404b5c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404b5d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x4171c0u;  /* 00404b5e MOV EAX,0x4171c0 */
    {   /* 00404b63 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00404b64 ADD ESP,0x1e0 */
        uint32_t a_ = c->r[4], b_ = 0x1e0u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00404b6a RET 0x8 */
}
void fn_00404b6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4171d8u);  /* 00404b6d MOV ECX,dword ptr [0x4171d8] */
    {   /* 00404b73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b75 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b77 PUSH 0x402 */
        uint32_t v_ = 0x402u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b7c PUSH 0x3e9 */
        uint32_t v_ = 0x3e9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b82 CALL dword ptr [0x4111c4] */
        uint32_t t_ = rd32(0x4111c4u);
        c->r[4] -= 4; wr32(c->r[4], 0x404b88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b88u) return;
    }
    c->eip = 0x404b82u; recomp_jump(c, 0x404b88u); return;
}
void fn_00404b82(X86 *RECOMP_CTX c) {
    {   /* 00404b82 CALL dword ptr [0x4111c4] */
        uint32_t t_ = rd32(0x4111c4u);
        c->r[4] -= 4; wr32(c->r[4], 0x404b88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b88u) return;
    }
    c->eip = 0x404b82u; recomp_jump(c, 0x404b88u); return;
}
void fn_00404b88(X86 *RECOMP_CTX c) {
    {   /* 00404b88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00404b89 CALL dword ptr [0x4111b8] */
        uint32_t t_ = rd32(0x4111b8u);
        c->r[4] -= 4; wr32(c->r[4], 0x404b8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x404b8fu) return;
    }
    c->eip = 0x404b89u; recomp_jump(c, 0x404b8fu); return;
}
void fn_00404b8f(X86 *RECOMP_CTX c) {
    {   /* 00404b8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00404b90 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00404b91 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x4171c0u;  /* 00404b92 MOV EAX,0x4171c0 */
    {   /* 00404b97 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00404b98 ADD ESP,0x1e0 */
        uint32_t a_ = c->r[4], b_ = 0x1e0u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00404b9e RET 0x8 */
}
void fn_00404be0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00404be0 MOV ECX,dword ptr [ESP + 0x4] */
    c->eip = 0x404be4u; recomp_jump(c, 0x405dddu); return;  /* 00404be4 JMP 0x405ddd */
}
void fn_00405a9d(X86 *RECOMP_CTX c) {
    {   /* 00405a9d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00405a9e MOV ESI,ECX */
    {   /* 00405aa0 CALL 0x405ab9 */
        c->r[4] -= 4; wr32(c->r[4], 0x405aa5u);
        recomp_call(c, 0x405ab9u);
        if (c->eip != 0x405aa5u) return;
    }
    c->eip = 0x405aa0u; recomp_jump(c, 0x405aa5u); return;
}
void fn_00405aa5(X86 *RECOMP_CTX c) {
    {   /* 00405aa5 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x405aaau; recomp_jump(c, 0x405ab3u); return; }  /* 00405aaa JE 0x405ab3 */
    c->eip = 0x405aaau; recomp_jump(c, 0x405aacu); return;
}
void fn_00405aac(X86 *RECOMP_CTX c) {
    {   /* 00405aac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405aad CALL 0x40611e */
        c->r[4] -= 4; wr32(c->r[4], 0x405ab2u);
        recomp_call(c, 0x40611eu);
        if (c->eip != 0x405ab2u) return;
    }
    c->eip = 0x405aadu; recomp_jump(c, 0x405ab2u); return;
}
void fn_00405ab2(X86 *RECOMP_CTX c) {
    {   /* 00405ab2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = c->r[6];  /* 00405ab3 MOV EAX,ESI */
    {   /* 00405ab5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00405ab6 RET 0x4 */
}
void fn_00405ab3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00405ab3 MOV EAX,ESI */
    {   /* 00405ab5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00405ab6 RET 0x4 */
}
void fn_00405b11(X86 *RECOMP_CTX c) {
    {   /* 00405b11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00405b12 MOV EBP,ESP */
    {   /* 00405b14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405b15 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00405b19 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 00405b1a MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 00405b1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 00405b1e MOV EAX,EBX */
    {   /* 00405b20 DEC EBX */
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
    {   /* 00405b21 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00405b23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00405b24 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x405b26u; recomp_jump(c, 0x405b5du); return; }  /* 00405b26 JE 0x405b5d */
    c->eip = 0x405b26u; recomp_jump(c, 0x405b28u); return;
}
void fn_00405b28(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 00405b28 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 00405b2b CMP dword ptr [ESI + 0x8],0x0 */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x405b2fu; recomp_jump(c, 0x405b42u); return; }  /* 00405b2f JNE 0x405b42 */
    c->eip = 0x405b2fu; recomp_jump(c, 0x405b31u); return;
}
void fn_00405b2b(X86 *RECOMP_CTX c) {
    {   /* 00405b2b CMP dword ptr [ESI + 0x8],0x0 */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x405b2fu; recomp_jump(c, 0x405b42u); return; }  /* 00405b2f JNE 0x405b42 */
    c->eip = 0x405b2fu; recomp_jump(c, 0x405b31u); return;
}
void fn_00405b31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 00405b31 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 00405b34 CMP EAX,dword ptr [ESI + 0x20] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x405b37u; recomp_jump(c, 0x405b42u); return; }  /* 00405b37 JAE 0x405b42 */
    c->eip = 0x405b37u; recomp_jump(c, 0x405b39u); return;
}
void fn_00405b39(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 00405b39 MOV CL,byte ptr [EDI] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00405b3b MOV byte ptr [EAX],CL */
    {   /* 00405b3d INC dword ptr [ESI + 0x1c] */
        uint32_t ad_ = (c->r[6] + 0x1cu);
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
    c->eip = 0x405b40u; recomp_jump(c, 0x405b52u); return;  /* 00405b40 JMP 0x405b52 */
}
void fn_00405b42(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8(c->r[7]));  /* 00405b42 MOVZX ECX,byte ptr [EDI] */
    c->r[0] = rd32(c->r[6]);  /* 00405b45 MOV EAX,dword ptr [ESI] */
    {   /* 00405b47 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00405b48 MOV ECX,ESI */
    {   /* 00405b4a CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x405b4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x405b4du) return;
    }
    c->eip = 0x405b4au; recomp_jump(c, 0x405b4du); return;
}
void fn_00405b4d(X86 *RECOMP_CTX c) {
    {   /* 00405b4d CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x405b50u; recomp_jump(c, 0x405b5du); return; }  /* 00405b50 JE 0x405b5d */
    c->eip = 0x405b50u; recomp_jump(c, 0x405b52u); return;
}
void fn_00405b52(X86 *RECOMP_CTX c) {
    {   /* 00405b52 INC EDI */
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
    {   /* 00405b53 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    c->r[0] = c->r[3];  /* 00405b56 MOV EAX,EBX */
    {   /* 00405b58 DEC EBX */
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
    {   /* 00405b59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x405b5bu; recomp_jump(c, 0x405b2bu); return; }  /* 00405b5b JNE 0x405b2b */
    c->eip = 0x405b5bu; recomp_jump(c, 0x405b5du); return;
}
void fn_00405b5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 00405b5d MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 00405b60 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00405b61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00405b62 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00405b63 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00405b64 RET 0x8 */
}
void fn_00405c15(X86 *RECOMP_CTX c) {
    {   /* 00405c15 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00405c16 MOV ESI,ECX */
    {   /* 00405c18 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405c1d CALL 0x4060c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x405c22u);
        recomp_call(c, 0x4060c0u);
        if (c->eip != 0x405c22u) return;
    }
    c->eip = 0x405c1du; recomp_jump(c, 0x405c22u); return;
}
void fn_00405c22(X86 *RECOMP_CTX c) {
    {   /* 00405c22 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00405c24 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x405c25u; recomp_jump(c, 0x405c2cu); return; }  /* 00405c25 JNE 0x405c2c */
    c->eip = 0x405c25u; recomp_jump(c, 0x405c27u); return;
}
void fn_00405c27(X86 *RECOMP_CTX c) {
    {   /* 00405c27 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00405c2a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00405c2b RET */
}
void fn_00405c2c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x200u);  /* 00405c2c LEA ECX,dword ptr [EAX + 0x200] */
    {   /* 00405c32 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405c34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405c35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00405c36 MOV ECX,ESI */
    {   /* 00405c38 CALL 0x405c42 */
        c->r[4] -= 4; wr32(c->r[4], 0x405c3du);
        recomp_call(c, 0x405c42u);
        if (c->eip != 0x405c3du) return;
    }
    c->eip = 0x405c38u; recomp_jump(c, 0x405c3du); return;
}
void fn_00405c3d(X86 *RECOMP_CTX c) {
    {   /* 00405c3d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00405c3f POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 00405c40 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00405c41 RET */
}
void fn_00406129(X86 *RECOMP_CTX c) {
L_00406129: ;
    {   /* 00406129 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_0040612a: ;
    c->r[5] = c->r[4];  /* 0040612a MOV EBP,ESP */
L_0040612c: ;
    {   /* 0040612c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_0040612d: ;
    {   /* 0040612d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_0040612e: ;
    {   /* 0040612e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_0040612f: ;
    {   /* 0040612f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
L_00406130: ;
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406130 MOV EAX,dword ptr [EBP + 0xc] */
L_00406133: ;
    {   /* 00406133 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
L_00406136: ;
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 00406136 MOV dword ptr [EBP + -0x4],EAX */
L_00406139: ;
    c->r[3] = rd32(c->fs_base);  /* 00406139 MOV EBX,dword ptr FS:[0x0] */
L_00406140: ;
    c->r[0] = rd32(c->r[3]);  /* 00406140 MOV EAX,dword ptr [EBX] */
L_00406142: ;
    wr32(c->fs_base, (uint32_t)(c->r[0]));  /* 00406142 MOV dword ptr FS:[0x0],EAX */
L_00406148: ;
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00406148 MOV EAX,dword ptr [EBP + 0x8] */
L_0040614b: ;
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040614b MOV EBX,dword ptr [EBP + 0xc] */
L_0040614e: ;
    c->r[4] = rd32((c->r[3] + 0xfffffffcu));  /* 0040614e MOV ESP,dword ptr [EBX + -0x4] */
L_00406151: ;
    c->r[5] = rd32((c->r[5] + 0xfffffffcu));  /* 00406151 MOV EBP,dword ptr [EBP + -0x4] */
L_00406154: ;
    {   /* 00406154 JMP EAX */
        uint32_t t_ = c->r[0];
        if (t_ >= 0x406129u && t_ < 0x406156u) {
        switch (t_) {
        case 0x406129u: RECOMP_BACKEDGE(c); goto L_00406129;
        case 0x40612au: RECOMP_BACKEDGE(c); goto L_0040612a;
        case 0x40612cu: RECOMP_BACKEDGE(c); goto L_0040612c;
        case 0x40612du: RECOMP_BACKEDGE(c); goto L_0040612d;
        case 0x40612eu: RECOMP_BACKEDGE(c); goto L_0040612e;
        case 0x40612fu: RECOMP_BACKEDGE(c); goto L_0040612f;
        case 0x406130u: RECOMP_BACKEDGE(c); goto L_00406130;
        case 0x406133u: RECOMP_BACKEDGE(c); goto L_00406133;
        case 0x406136u: RECOMP_BACKEDGE(c); goto L_00406136;
        case 0x406139u: RECOMP_BACKEDGE(c); goto L_00406139;
        case 0x406140u: RECOMP_BACKEDGE(c); goto L_00406140;
        case 0x406142u: RECOMP_BACKEDGE(c); goto L_00406142;
        case 0x406148u: RECOMP_BACKEDGE(c); goto L_00406148;
        case 0x40614bu: RECOMP_BACKEDGE(c); goto L_0040614b;
        case 0x40614eu: RECOMP_BACKEDGE(c); goto L_0040614e;
        case 0x406151u: RECOMP_BACKEDGE(c); goto L_00406151;
        case 0x406154u: RECOMP_BACKEDGE(c); goto L_00406154;
        default: break;
        }
        }
        c->eip = 0x406154u; recomp_jump(c, t_); return;
    }
}
void fn_0040615d(X86 *RECOMP_CTX c) {
L_0040615d: ;
    {   /* 0040615d POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
L_0040615e: ;
    {   /* 0040615e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
L_0040615f: ;
    {   /* 0040615f XCHG dword ptr [ESP],EAX */
        uint32_t ad_ = c->r[4];
        uint32_t t_ = recomp_lock_xchg32(ad_, (uint32_t)(c->r[0]));
        c->r[0] = t_;
    }
L_00406162: ;
    {   /* 00406162 JMP EAX */
        uint32_t t_ = c->r[0];
        if (t_ >= 0x40615du && t_ < 0x406164u) {
        switch (t_) {
        case 0x40615du: RECOMP_BACKEDGE(c); goto L_0040615d;
        case 0x40615eu: RECOMP_BACKEDGE(c); goto L_0040615e;
        case 0x40615fu: RECOMP_BACKEDGE(c); goto L_0040615f;
        case 0x406162u: RECOMP_BACKEDGE(c); goto L_00406162;
        default: break;
        }
        }
        c->eip = 0x406162u; recomp_jump(c, t_); return;
    }
}
void fn_00406164(X86 *RECOMP_CTX c) {
L_00406164: ;
    {   /* 00406164 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
L_00406165: ;
    {   /* 00406165 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
L_00406166: ;
    {   /* 00406166 XCHG dword ptr [ESP],EAX */
        uint32_t ad_ = c->r[4];
        uint32_t t_ = recomp_lock_xchg32(ad_, (uint32_t)(c->r[0]));
        c->r[0] = t_;
    }
L_00406169: ;
    {   /* 00406169 JMP EAX */
        uint32_t t_ = c->r[0];
        if (t_ >= 0x406164u && t_ < 0x40616bu) {
        switch (t_) {
        case 0x406164u: RECOMP_BACKEDGE(c); goto L_00406164;
        case 0x406165u: RECOMP_BACKEDGE(c); goto L_00406165;
        case 0x406166u: RECOMP_BACKEDGE(c); goto L_00406166;
        case 0x406169u: RECOMP_BACKEDGE(c); goto L_00406169;
        default: break;
        }
        }
        c->eip = 0x406169u; recomp_jump(c, t_); return;
    }
}
void fn_0040616b(X86 *RECOMP_CTX c) {
    {   /* 0040616b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040616c MOV EBP,ESP */
    {   /* 0040616e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040616f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406170 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406171 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406172 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00406173 MOV EAX,dword ptr FS:[0x0] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 00406179 MOV dword ptr [EBP + -0x8],EAX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x406193u));  /* 0040617c MOV dword ptr [EBP + -0x4],0x406193 */
    {   /* 00406183 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406185 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406188 PUSH dword ptr [EBP + -0x4] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffffcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040618b PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040618e CALL 0x40fd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x406193u);
        recomp_call(c, 0x40fd10u);
        if (c->eip != 0x406193u) return;
    }
    c->eip = 0x40618eu; recomp_jump(c, 0x406193u); return;
}
void fn_00406193(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406193 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00406196 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00406199 AND AL,0xfd */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfdu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0040619b MOV ECX,dword ptr [EBP + 0xc] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0040619e MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32(c->fs_base);  /* 004061a1 MOV EAX,dword ptr FS:[0x0] */
    c->r[3] = rd32((c->r[5] + 0xfffffff8u));  /* 004061a7 MOV EBX,dword ptr [EBP + -0x8] */
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 004061aa MOV dword ptr [EBX],EAX */
    wr32(c->fs_base, (uint32_t)(c->r[3]));  /* 004061ac MOV dword ptr FS:[0x0],EBX */
    {   /* 004061b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004061b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004061b5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 004061b6 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004061b7 RET 0x8 */
}
void fn_004061ba(X86 *RECOMP_CTX c) {
    {   /* 004061ba PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004061bb MOV EBP,ESP */
    {   /* 004061bd SUB ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    {   /* 004061c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eflags_df = 0;  /* 004061c3 CLD */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 004061c4 MOV dword ptr [EBP + -0x4],EAX */
    {   /* 004061c7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004061c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061cc PUSH dword ptr [EBP + -0x4] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffffcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061cf PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061d2 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061d5 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061d8 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004061db CALL 0x40843f */
        c->r[4] -= 4; wr32(c->r[4], 0x4061e0u);
        recomp_call(c, 0x40843fu);
        if (c->eip != 0x4061e0u) return;
    }
    c->eip = 0x4061dbu; recomp_jump(c, 0x4061e0u); return;
}
void fn_004061e0(X86 *RECOMP_CTX c) {
    {   /* 004061e0 ADD ESP,0x20 */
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
    wr32((c->r[5] + 0x14u), (uint32_t)(c->r[0]));  /* 004061e3 MOV dword ptr [EBP + 0x14],EAX */
    {   /* 004061e6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004061e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004061e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 004061e9 MOV EAX,dword ptr [EBP + 0x14] */
    c->r[4] = c->r[5];  /* 004061ec MOV ESP,EBP */
    {   /* 004061ee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004061ef RET */
}
void fn_004061f0(X86 *RECOMP_CTX c) {
    {   /* 004061f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004061f1 MOV EBP,ESP */
    {   /* 004061f3 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004061f6 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 004061f9 AND dword ptr [EBP + -0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004061fd MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 00406200 MOV dword ptr [EBP + -0xc],EAX */
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 00406203 MOV EAX,dword ptr [EBP + 0x14] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x406244u));  /* 00406206 MOV dword ptr [EBP + -0x10],0x406244 */
    {   /* 0040620d INC EAX */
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
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 0040620e MOV dword ptr [EBP + -0x8],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 00406211 MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = rd32(c->fs_base);  /* 00406214 MOV EAX,dword ptr FS:[0x0] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 0040621a MOV dword ptr [EBP + -0x14],EAX */
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 0040621d LEA EAX,dword ptr [EBP + -0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[0]));  /* 00406223 MOV dword ptr FS:[0x0],EAX */
    {   /* 00406229 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040622c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040622d PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406230 CALL 0x408c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x406235u);
        recomp_call(c, 0x408c40u);
        if (c->eip != 0x406235u) return;
    }
    c->eip = 0x406230u; recomp_jump(c, 0x406235u); return;
}
void fn_00406235(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00406235 MOV ECX,EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffecu));  /* 00406237 MOV EAX,dword ptr [EBP + -0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[0]));  /* 0040623a MOV dword ptr FS:[0x0],EAX */
    c->r[0] = c->r[1];  /* 00406240 MOV EAX,ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00406242 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00406243 RET */
}
void fn_00406244(X86 *RECOMP_CTX c) {
    {   /* 00406244 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00406245 MOV EBP,ESP */
    c->eflags_df = 0;  /* 00406247 CLD */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406248 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040624b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040624d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040624e PUSH dword ptr [EAX + 0x10] */
        uint32_t v_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406251 PUSH dword ptr [EAX + 0x8] */
        uint32_t v_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406254 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406256 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406259 PUSH dword ptr [EAX + 0xc] */
        uint32_t v_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040625c PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040625f CALL 0x40843f */
        c->r[4] -= 4; wr32(c->r[4], 0x406264u);
        recomp_call(c, 0x40843fu);
        if (c->eip != 0x406264u) return;
    }
    c->eip = 0x40625fu; recomp_jump(c, 0x406264u); return;
}
void fn_00406264(X86 *RECOMP_CTX c) {
    {   /* 00406264 ADD ESP,0x20 */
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
    {   /* 00406267 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00406268 RET */
}
void fn_00406269(X86 *RECOMP_CTX c) {
    {   /* 00406269 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040626a MOV EBP,ESP */
    {   /* 0040626c SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    {   /* 0040626f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406271 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406272 AND dword ptr [EBP + -0x28],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x40631du));  /* 00406276 MOV dword ptr [EBP + -0x24],0x40631d */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0040627d MOV EAX,dword ptr [EBP + 0x18] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 00406280 MOV dword ptr [EBP + -0x20],EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406283 MOV EAX,dword ptr [EBP + 0xc] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 00406286 MOV dword ptr [EBP + -0x1c],EAX */
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 00406289 MOV EAX,dword ptr [EBP + 0x1c] */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0040628c MOV dword ptr [EBP + -0x18],EAX */
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 0040628f MOV EAX,dword ptr [EBP + 0x20] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 00406292 MOV dword ptr [EBP + -0x14],EAX */
    {   /* 00406295 AND dword ptr [EBP + -0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00406299 AND dword ptr [EBP + -0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040629d AND dword ptr [EBP + -0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004062a1 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x4062efu));  /* 004062a5 MOV dword ptr [EBP + -0x10],0x4062ef */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[4]));  /* 004062ac MOV dword ptr [EBP + -0xc],ESP */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[5]));  /* 004062af MOV dword ptr [EBP + -0x8],EBP */
    c->r[0] = rd32(c->fs_base);  /* 004062b2 MOV EAX,dword ptr FS:[0x0] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[0]));  /* 004062b8 MOV dword ptr [EBP + -0x28],EAX */
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 004062bb LEA EAX,dword ptr [EBP + -0x28] */
    wr32(c->fs_base, (uint32_t)(c->r[0]));  /* 004062c1 MOV dword ptr FS:[0x0],EAX */
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(0x1u));  /* 004062c7 MOV dword ptr [EBP + -0x34],0x1 */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004062ce MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[0]));  /* 004062d1 MOV dword ptr [EBP + -0x30],EAX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 004062d4 MOV EAX,dword ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 004062d7 MOV dword ptr [EBP + -0x2c],EAX */
    c->r[0] = (c->r[5] + 0xffffffd0u);  /* 004062da LEA EAX,dword ptr [EBP + -0x30] */
    {   /* 004062dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004062de MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 004062e1 PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004062e3 CALL dword ptr [0x417290] */
        uint32_t t_ = rd32(0x417290u);
        c->r[4] -= 4; wr32(c->r[4], 0x4062e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4062e9u) return;
    }
    c->eip = 0x4062e3u; recomp_jump(c, 0x4062e9u); return;
}
void fn_004062e9(X86 *RECOMP_CTX c) {
    {   /* 004062e9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004062ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004062eb AND dword ptr [EBP + -0x34],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffccu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004062ef CMP dword ptr [EBP + -0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4062f3u; recomp_jump(c, 0x40630cu); return; }  /* 004062f3 JE 0x40630c */
    c->eip = 0x4062f3u; recomp_jump(c, 0x4062f5u); return;
}
void fn_004062ef(X86 *RECOMP_CTX c) {
    {   /* 004062ef CMP dword ptr [EBP + -0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4062f3u; recomp_jump(c, 0x40630cu); return; }  /* 004062f3 JE 0x40630c */
    c->eip = 0x4062f3u; recomp_jump(c, 0x4062f5u); return;
}
void fn_004062f5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->fs_base);  /* 004062f5 MOV EBX,dword ptr FS:[0x0] */
    c->r[0] = rd32(c->r[3]);  /* 004062fc MOV EAX,dword ptr [EBX] */
    c->r[3] = rd32((c->r[5] + 0xffffffd8u));  /* 004062fe MOV EBX,dword ptr [EBP + -0x28] */
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 00406301 MOV dword ptr [EBX],EAX */
    wr32(c->fs_base, (uint32_t)(c->r[3]));  /* 00406303 MOV dword ptr FS:[0x0],EBX */
    c->eip = 0x40630au; recomp_jump(c, 0x406315u); return;  /* 0040630a JMP 0x406315 */
}
void fn_0040630c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 0040630c MOV EAX,dword ptr [EBP + -0x28] */
    wr32(c->fs_base, (uint32_t)(c->r[0]));  /* 0040630f MOV dword ptr FS:[0x0],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffccu));  /* 00406315 MOV EAX,dword ptr [EBP + -0x34] */
    {   /* 00406318 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00406319 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040631a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040631b LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040631c RET */
}
void fn_00406315(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffccu));  /* 00406315 MOV EAX,dword ptr [EBP + -0x34] */
    {   /* 00406318 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00406319 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040631a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040631b LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040631c RET */
}
void fn_0040631d(X86 *RECOMP_CTX c) {
    {   /* 0040631d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040631e MOV EBP,ESP */
    {   /* 00406320 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406321 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406322 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eflags_df = 0;  /* 00406323 CLD */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00406324 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00406327 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0040632a AND EAX,0x66 */
        uint32_t r_ = (c->r[0] & 0x66u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040632d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40632fu; recomp_jump(c, 0x406340u); return; }  /* 0040632f JE 0x406340 */
    c->eip = 0x40632fu; recomp_jump(c, 0x406331u); return;
}
void fn_00406331(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406331 MOV EAX,dword ptr [EBP + 0xc] */
    wr32((c->r[0] + 0x24u), (uint32_t)(0x1u));  /* 00406334 MOV dword ptr [EAX + 0x24],0x1 */
    {   /* 0040633b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040633d POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40633eu; recomp_jump(c, 0x40638du); return;  /* 0040633e JMP 0x40638d */
}
void fn_00406340(X86 *RECOMP_CTX c) {
    {   /* 00406340 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406342 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00406345 PUSH dword ptr [EAX + 0x14] */
        uint32_t v_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406348 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040634b PUSH dword ptr [EAX + 0x10] */
        uint32_t v_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040634e MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00406351 PUSH dword ptr [EAX + 0x8] */
        uint32_t v_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406354 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406356 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00406359 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040635c PUSH dword ptr [EAX + 0xc] */
        uint32_t v_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040635f PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406362 CALL 0x40843f */
        c->r[4] -= 4; wr32(c->r[4], 0x406367u);
        recomp_call(c, 0x40843fu);
        if (c->eip != 0x406367u) return;
    }
    c->eip = 0x406362u; recomp_jump(c, 0x406367u); return;
}
void fn_00406367(X86 *RECOMP_CTX c) {
    {   /* 00406367 ADD ESP,0x20 */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040636a MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040636d CMP dword ptr [EAX + 0x24],0x0 */
        uint32_t ad_ = (c->r[0] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x406371u; recomp_jump(c, 0x40637eu); return; }  /* 00406371 JNE 0x40637e */
    c->eip = 0x406371u; recomp_jump(c, 0x406373u); return;
}
void fn_00406373(X86 *RECOMP_CTX c) {
    {   /* 00406373 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406376 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406379 CALL 0x40616b */
        c->r[4] -= 4; wr32(c->r[4], 0x40637eu);
        recomp_call(c, 0x40616bu);
        if (c->eip != 0x40637eu) return;
    }
    c->eip = 0x406379u; recomp_jump(c, 0x40637eu); return;
}
void fn_0040637e(X86 *RECOMP_CTX c) {
L_0040637e: ;
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040637e MOV EBX,dword ptr [EBP + 0xc] */
L_00406381: ;
    c->r[4] = rd32((c->r[3] + 0x1cu));  /* 00406381 MOV ESP,dword ptr [EBX + 0x1c] */
L_00406384: ;
    c->r[5] = rd32((c->r[3] + 0x20u));  /* 00406384 MOV EBP,dword ptr [EBX + 0x20] */
L_00406387: ;
    {   /* 00406387 JMP dword ptr [EBX + 0x18] */
        uint32_t t_ = rd32((c->r[3] + 0x18u));
        if (t_ >= 0x40637eu && t_ < 0x40638au) {
        switch (t_) {
        case 0x40637eu: RECOMP_BACKEDGE(c); goto L_0040637e;
        case 0x406381u: RECOMP_BACKEDGE(c); goto L_00406381;
        case 0x406384u: RECOMP_BACKEDGE(c); goto L_00406384;
        case 0x406387u: RECOMP_BACKEDGE(c); goto L_00406387;
        default: break;
        }
        }
        c->eip = 0x406387u; recomp_jump(c, t_); return;
    }
}
void fn_0040638d(X86 *RECOMP_CTX c) {
    {   /* 0040638d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040638e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040638f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00406390 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00406391 RET */
}
void fn_00406392(X86 *RECOMP_CTX c) {
    {   /* 00406392 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00406393 MOV EBP,ESP */
    {   /* 00406395 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406396 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406397 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406398 CMP dword ptr [EBP + 0xc],0x0 */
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
    {   /* 0040639c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0040639d MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 004063a0 MOV ESI,dword ptr [EDI + 0xc] */
    c->r[3] = rd32((c->r[7] + 0x10u));  /* 004063a3 MOV EBX,dword ptr [EDI + 0x10] */
    c->r[0] = c->r[6];  /* 004063a6 MOV EAX,ESI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[6]));  /* 004063a8 MOV dword ptr [EBP + 0x8],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 004063ab MOV dword ptr [EBP + -0x4],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4063aeu; recomp_jump(c, 0x4063e9u); return; }  /* 004063ae JL 0x4063e9 */
    c->eip = 0x4063aeu; recomp_jump(c, 0x4063b0u); return;
}
void fn_004063b0(X86 *RECOMP_CTX c) {
    {   /* 004063b0 CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4063b3u; recomp_jump(c, 0x4063bau); return; }  /* 004063b3 JNE 0x4063ba */
    c->eip = 0x4063b3u; recomp_jump(c, 0x4063b5u); return;
}
void fn_004063b5(X86 *RECOMP_CTX c) {
    {   /* 004063b5 CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x4063bau);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x4063bau) return;
    }
    c->eip = 0x4063b5u; recomp_jump(c, 0x4063bau); return;
}
void fn_004063ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 004063ba MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 004063bd DEC ESI */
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
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 004063be LEA EAX,dword ptr [ESI + ESI*0x4] */
    {   /* 004063c1 CMP dword ptr [EBX + EAX*0x4 + 0x4],ECX */
        uint32_t ad_ = (c->r[3] + c->r[0] * 4u + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[3] + c->r[0] * 4u);  /* 004063c5 LEA EAX,dword ptr [EBX + EAX*0x4] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4063c8u; recomp_jump(c, 0x4063cfu); return; }  /* 004063c8 JGE 0x4063cf */
    c->eip = 0x4063c8u; recomp_jump(c, 0x4063cau); return;
}
void fn_004063ca(X86 *RECOMP_CTX c) {
    {   /* 004063ca CMP ECX,dword ptr [EAX + 0x8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4063cdu; recomp_jump(c, 0x4063d4u); return; }  /* 004063cd JLE 0x4063d4 */
    c->eip = 0x4063cdu; recomp_jump(c, 0x4063cfu); return;
}
void fn_004063cf(X86 *RECOMP_CTX c) {
    {   /* 004063cf CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4063d2u; recomp_jump(c, 0x4063e0u); return; }  /* 004063d2 JNE 0x4063e0 */
    c->eip = 0x4063d2u; recomp_jump(c, 0x4063d4u); return;
}
void fn_004063d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004063d4 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 004063d7 DEC dword ptr [EBP + 0xc] */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 004063da MOV dword ptr [EBP + -0x4],EAX */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[6]));  /* 004063dd MOV dword ptr [EBP + 0x8],ESI */
    {   /* 004063e0 CMP dword ptr [EBP + 0xc],0x0 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4063e4u; recomp_jump(c, 0x4063b0u); return; }  /* 004063e4 JGE 0x4063b0 */
    c->eip = 0x4063e4u; recomp_jump(c, 0x4063e6u); return;
}
void fn_004063e0(X86 *RECOMP_CTX c) {
    {   /* 004063e0 CMP dword ptr [EBP + 0xc],0x0 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4063e4u; recomp_jump(c, 0x4063b0u); return; }  /* 004063e4 JGE 0x4063b0 */
    c->eip = 0x4063e4u; recomp_jump(c, 0x4063e6u); return;
}
void fn_004063e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004063e6 MOV EAX,dword ptr [EBP + -0x4] */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 004063e9 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 004063ec INC ESI */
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
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004063ed MOV dword ptr [ECX],ESI */
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 004063ef MOV ECX,dword ptr [EBP + 0x18] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 004063f2 MOV dword ptr [ECX],EAX */
    {   /* 004063f4 CMP EAX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4063f7u; recomp_jump(c, 0x4063fdu); return; }  /* 004063f7 JA 0x4063fd */
    c->eip = 0x4063f7u; recomp_jump(c, 0x4063f9u); return;
}
void fn_004063e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 004063e9 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 004063ec INC ESI */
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
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004063ed MOV dword ptr [ECX],ESI */
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 004063ef MOV ECX,dword ptr [EBP + 0x18] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 004063f2 MOV dword ptr [ECX],EAX */
    {   /* 004063f4 CMP EAX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4063f7u; recomp_jump(c, 0x4063fdu); return; }  /* 004063f7 JA 0x4063fd */
    c->eip = 0x4063f7u; recomp_jump(c, 0x4063f9u); return;
}
void fn_004063f9(X86 *RECOMP_CTX c) {
    {   /* 004063f9 CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4063fbu; recomp_jump(c, 0x406402u); return; }  /* 004063fb JBE 0x406402 */
    c->eip = 0x4063fbu; recomp_jump(c, 0x4063fdu); return;
}
void fn_004063fd(X86 *RECOMP_CTX c) {
    {   /* 004063fd CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x406402u);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x406402u) return;
    }
    c->eip = 0x4063fdu; recomp_jump(c, 0x406402u); return;
}
void fn_00406402(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 00406402 LEA EAX,dword ptr [ESI + ESI*0x4] */
    {   /* 00406405 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00406406 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[3] + c->r[0] * 4u);  /* 00406407 LEA EAX,dword ptr [EBX + EAX*0x4] */
    {   /* 0040640a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040640b LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040640c RET */
}
void fn_00406410(X86 *RECOMP_CTX c) {
    {   /* 00406410 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00406411 MOV EBP,ESP */
    {   /* 00406413 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406414 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406415 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406416 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406417 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406419 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040641b PUSH 0x406428 */
        uint32_t v_ = 0x406428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406420 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406423 CALL 0x40fd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x406428u);
        recomp_call(c, 0x40fd10u);
        if (c->eip != 0x406428u) return;
    }
    c->eip = 0x406423u; recomp_jump(c, 0x406428u); return;
}
void fn_00406428(X86 *RECOMP_CTX c) {
    {   /* 00406428 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00406429 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040642a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040642b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0040642c MOV ESP,EBP */
    {   /* 0040642e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040642f RET */
}
void fn_00406430(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00406430 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00406434 TEST dword ptr [ECX + 0x4],0x6 */
        uint32_t r_ = (rd32((c->r[1] + 0x4u)) & 0x6u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x1u;  /* 0040643b MOV EAX,0x1 */
    if (c->eflags_zf) { c->eip = 0x406440u; recomp_jump(c, 0x406451u); return; }  /* 00406440 JE 0x406451 */
    c->eip = 0x406440u; recomp_jump(c, 0x406442u); return;
}
void fn_00406442(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00406442 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00406446 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0040644a MOV dword ptr [EDX],EAX */
    c->r[0] = 0x3u;  /* 0040644c MOV EAX,0x3 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00406451 RET */
}
void fn_00406451(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00406451 RET */
}
void fn_00406452(X86 *RECOMP_CTX c) {
    {   /* 00406452 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406453 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406454 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00406455 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00406459 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040645a PUSH -0x2 */
        uint32_t v_ = 0xfffffffeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040645c PUSH 0x406430 */
        uint32_t v_ = 0x406430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406461 PUSH dword ptr FS:[0x0] */
        uint32_t v_ = rd32(c->fs_base);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00406468 MOV dword ptr FS:[0x0],ESP */
        wr32(c->fs_base, (uint32_t)(c->r[4]));
        c->eip = 0x406468u;
        { jmp_buf *b_ = recomp_seh_frame_enter(c); if (setjmp(*b_)) { recomp_seh_land(c); return; } }
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0040646f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 00406473 MOV EBX,dword ptr [EAX + 0x8] */
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 00406476 MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 00406479 CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40647cu; recomp_jump(c, 0x4064acu); return; }  /* 0040647c JE 0x4064ac */
    c->eip = 0x40647cu; recomp_jump(c, 0x40647eu); return;
}
void fn_0040646f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0040646f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 00406473 MOV EBX,dword ptr [EAX + 0x8] */
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 00406476 MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 00406479 CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40647cu; recomp_jump(c, 0x4064acu); return; }  /* 0040647c JE 0x4064ac */
    c->eip = 0x40647cu; recomp_jump(c, 0x40647eu); return;
}
void fn_0040647e(X86 *RECOMP_CTX c) {
    {   /* 0040647e CMP ESI,dword ptr [ESP + 0x24] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[4] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x406482u; recomp_jump(c, 0x4064acu); return; }  /* 00406482 JE 0x4064ac */
    c->eip = 0x406482u; recomp_jump(c, 0x406484u); return;
}
void fn_00406484(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] + c->r[6] * 2u);  /* 00406484 LEA ESI,dword ptr [ESI + ESI*0x2] */
    c->r[1] = rd32((c->r[3] + c->r[6] * 4u));  /* 00406487 MOV ECX,dword ptr [EBX + ESI*0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0040648a MOV dword ptr [ESP + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0040648e MOV dword ptr [EAX + 0xc],ECX */
    {   /* 00406491 CMP dword ptr [EBX + ESI*0x4 + 0x4],0x0 */
        uint32_t ad_ = (c->r[3] + c->r[6] * 4u + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x406496u; recomp_jump(c, 0x4064aau); return; }  /* 00406496 JNE 0x4064aa */
    c->eip = 0x406496u; recomp_jump(c, 0x406498u); return;
}
void fn_00406498(X86 *RECOMP_CTX c) {
    {   /* 00406498 PUSH 0x101 */
        uint32_t v_ = 0x101u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[3] + c->r[6] * 4u + 0x8u));  /* 0040649d MOV EAX,dword ptr [EBX + ESI*0x4 + 0x8] */
    {   /* 004064a1 CALL 0x4064e6 */
        c->r[4] -= 4; wr32(c->r[4], 0x4064a6u);
        recomp_call(c, 0x4064e6u);
        if (c->eip != 0x4064a6u) return;
    }
    c->eip = 0x4064a1u; recomp_jump(c, 0x4064a6u); return;
}
void fn_004064a6(X86 *RECOMP_CTX c) {
    {   /* 004064a6 CALL dword ptr [EBX + ESI*0x4 + 0x8] */
        uint32_t t_ = rd32((c->r[3] + c->r[6] * 4u + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4064aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4064aau) return;
    }
    c->eip = 0x4064a6u; recomp_jump(c, 0x4064aau); return;
}
void fn_004064aa(X86 *RECOMP_CTX c) {
    c->eip = 0x4064aau; recomp_jump(c, 0x40646fu); return;  /* 004064aa JMP 0x40646f */
}
void fn_004064ac(X86 *RECOMP_CTX c) {
    {   /* 004064ac POP dword ptr FS:[0x0] */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        wr32(c->fs_base, (uint32_t)(v_));
        c->eip = 0x4064acu; recomp_seh_frame_leave(c);
    }
    {   /* 004064b3 ADD ESP,0xc */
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
    {   /* 004064b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004064b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004064b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004064b9 RET */
}
void fn_004064ba(X86 *RECOMP_CTX c) {
    {   /* 004064ba XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->fs_base);  /* 004064bc MOV ECX,dword ptr FS:[0x0] */
    {   /* 004064c3 CMP dword ptr [ECX + 0x4],0x406430 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x406430u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4064cau; recomp_jump(c, 0x4064dcu); return; }  /* 004064ca JNE 0x4064dc */
    c->eip = 0x4064cau; recomp_jump(c, 0x4064ccu); return;
}
void fn_004064cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 004064cc MOV EDX,dword ptr [ECX + 0xc] */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 004064cf MOV EDX,dword ptr [EDX + 0xc] */
    {   /* 004064d2 CMP dword ptr [ECX + 0x8],EDX */
        uint32_t ad_ = (c->r[1] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4064d5u; recomp_jump(c, 0x4064dcu); return; }  /* 004064d5 JNE 0x4064dc */
    c->eip = 0x4064d5u; recomp_jump(c, 0x4064d7u); return;
}
void fn_004064d7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 004064d7 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004064dc RET */
}
void fn_004064dc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004064dc RET */
}
void fn_004064dd(X86 *RECOMP_CTX c) {
    {   /* 004064dd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004064de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4143f4u;  /* 004064df MOV EBX,0x4143f4 */
    c->eip = 0x4064e4u; recomp_jump(c, 0x4064f0u); return;  /* 004064e4 JMP 0x4064f0 */
}
void fn_004064e6(X86 *RECOMP_CTX c) {
    {   /* 004064e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004064e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4143f4u;  /* 004064e8 MOV EBX,0x4143f4 */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004064ed MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[1]));  /* 004064f0 MOV dword ptr [EBX + 0x8],ECX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 004064f3 MOV dword ptr [EBX + 0x4],EAX */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[5]));  /* 004064f6 MOV dword ptr [EBX + 0xc],EBP */
    {   /* 004064f9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004064fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004064fb RET 0x4 */
}
void fn_004064f0(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[1]));  /* 004064f0 MOV dword ptr [EBX + 0x8],ECX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 004064f3 MOV dword ptr [EBX + 0x4],EAX */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[5]));  /* 004064f6 MOV dword ptr [EBX + 0xc],EBP */
    {   /* 004064f9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004064fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004064fb RET 0x4 */
}
void fn_004066d6(X86 *RECOMP_CTX c) {
    {   /* 004066d6 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004066d8 CALL 0x407975 */
        c->r[4] -= 4; wr32(c->r[4], 0x4066ddu);
        recomp_call(c, 0x407975u);
        if (c->eip != 0x4066ddu) return;
    }
    c->eip = 0x4066d8u; recomp_jump(c, 0x4066ddu); return;
}
void fn_004066dd(X86 *RECOMP_CTX c) {
    {   /* 004066dd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004066de RET */
}
void fn_00407086(X86 *RECOMP_CTX c) {
    {   /* 00407086 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407088 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040708a PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040708e CALL 0x407097 */
        c->r[4] -= 4; wr32(c->r[4], 0x407093u);
        recomp_call(c, 0x407097u);
        if (c->eip != 0x407093u) return;
    }
    c->eip = 0x40708eu; recomp_jump(c, 0x407093u); return;
}
void fn_00407093(X86 *RECOMP_CTX c) {
    {   /* 00407093 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00407096 RET */
}
void fn_004077ac(X86 *RECOMP_CTX c) {
    {   /* 004077ac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004077ad MOV EBP,ESP */
    {   /* 004077af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077b1 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077b4 CALL 0x40bd51 */
        c->r[4] -= 4; wr32(c->r[4], 0x4077b9u);
        recomp_call(c, 0x40bd51u);
        if (c->eip != 0x4077b9u) return;
    }
    c->eip = 0x4077b4u; recomp_jump(c, 0x4077b9u); return;
}
void fn_004077b9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004077b9 MOV ESI,EAX */
    c->r[0] = (c->r[5] + 0x10u);  /* 004077bb LEA EAX,dword ptr [EBP + 0x10] */
    {   /* 004077be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077bf PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077c2 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077c5 CALL 0x40a9f5 */
        c->r[4] -= 4; wr32(c->r[4], 0x4077cau);
        recomp_call(c, 0x40a9f5u);
        if (c->eip != 0x4077cau) return;
    }
    c->eip = 0x4077c5u; recomp_jump(c, 0x4077cau); return;
}
void fn_004077ca(X86 *RECOMP_CTX c) {
    {   /* 004077ca PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 004077cd MOV EDI,EAX */
    {   /* 004077cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004077d0 CALL 0x40bdde */
        c->r[4] -= 4; wr32(c->r[4], 0x4077d5u);
        recomp_call(c, 0x40bddeu);
        if (c->eip != 0x4077d5u) return;
    }
    c->eip = 0x4077d0u; recomp_jump(c, 0x4077d5u); return;
}
void fn_004077d5(X86 *RECOMP_CTX c) {
    {   /* 004077d5 ADD ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    c->r[0] = c->r[7];  /* 004077d8 MOV EAX,EDI */
    {   /* 004077da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004077db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004077dc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004077dd RET */
}
void fn_0040796a(X86 *RECOMP_CTX c) {
    c->r[4] = rd32((c->r[5] + 0xffffffe8u));  /* 0040796a MOV ESP,dword ptr [EBP + -0x18] */
    {   /* 0040796d PUSH dword ptr [EBP + -0x68] */
        uint32_t v_ = rd32((c->r[5] + 0xffffff98u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00407970 CALL 0x407086 */
        c->r[4] -= 4; wr32(c->r[4], 0x407975u);
        recomp_call(c, 0x407086u);
        if (c->eip != 0x407975u) return;
    }
    c->eip = 0x407970u; recomp_jump(c, 0x407975u); return;
}
void fn_00408004(X86 *RECOMP_CTX c) {
    {   /* 00408004 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00408005 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 00408009 MOVSX EAX,byte ptr [ESI] */
    {   /* 0040800c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040800d CALL 0x406d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x408012u);
        recomp_call(c, 0x406d80u);
        if (c->eip != 0x408012u) return;
    }
    c->eip = 0x40800du; recomp_jump(c, 0x408012u); return;
}
void fn_00408012(X86 *RECOMP_CTX c) {
    {   /* 00408012 CMP EAX,0x65 */
        uint32_t a_ = c->r[0], b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408015 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x408016u; recomp_jump(c, 0x408044u); return; }  /* 00408016 JE 0x408044 */
    c->eip = 0x408016u; recomp_jump(c, 0x408018u); return;
}
void fn_00408018(X86 *RECOMP_CTX c) {
    {   /* 00408018 INC ESI */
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
    {   /* 00408019 CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x408020u; recomp_jump(c, 0x408031u); return; }  /* 00408020 JLE 0x408031 */
    c->eip = 0x408020u; recomp_jump(c, 0x408022u); return;
}
void fn_00408022(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 00408022 MOVSX EAX,byte ptr [ESI] */
    {   /* 00408025 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408027 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408028 CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40802du);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40802du) return;
    }
    c->eip = 0x408028u; recomp_jump(c, 0x40802du); return;
}
void fn_0040802d(X86 *RECOMP_CTX c) {
    {   /* 0040802d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040802e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40802fu; recomp_jump(c, 0x408040u); return;  /* 0040802f JMP 0x408040 */
}
void fn_00408031(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[6]));  /* 00408031 MOVSX EAX,byte ptr [ESI] */
    c->r[1] = rd32(0x4146d8u);  /* 00408034 MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040803a MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040803d AND EAX,0x4 */
        uint32_t r_ = (c->r[0] & 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408040 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408042u; recomp_jump(c, 0x408018u); return; }  /* 00408042 JNE 0x408018 */
    c->eip = 0x408042u; recomp_jump(c, 0x408044u); return;
}
void fn_00408040(X86 *RECOMP_CTX c) {
    {   /* 00408040 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408042u; recomp_jump(c, 0x408018u); return; }  /* 00408042 JNE 0x408018 */
    c->eip = 0x408042u; recomp_jump(c, 0x408044u); return;
}
void fn_00408044(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x4148e8u)) & 0xffu);  /* 00408044 MOV CL,byte ptr [0x4148e8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0040804a MOV AL,byte ptr [ESI] */
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[1]));  /* 0040804c MOV byte ptr [ESI],CL */
    {   /* 0040804e INC ESI */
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
L_0040804f: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0040804f MOV CL,byte ptr [ESI] */
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 00408051 MOV byte ptr [ESI],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 00408053 MOV AL,CL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 00408055 MOV CL,byte ptr [ESI] */
    {   /* 00408057 INC ESI */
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
    {   /* 00408058 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040804f; }  /* 0040805a JNE 0x40804f */
    c->eip = 0x40805au; recomp_jump(c, 0x40805cu); return;
}
void fn_0040804f(X86 *RECOMP_CTX c) {
L_0040804f: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0040804f MOV CL,byte ptr [ESI] */
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 00408051 MOV byte ptr [ESI],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 00408053 MOV AL,CL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 00408055 MOV CL,byte ptr [ESI] */
    {   /* 00408057 INC ESI */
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
    {   /* 00408058 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040804f; }  /* 0040805a JNE 0x40804f */
    c->eip = 0x40805au; recomp_jump(c, 0x40805cu); return;
}
void fn_0040805c(X86 *RECOMP_CTX c) {
    {   /* 0040805c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040805d RET */
}
void fn_0040805e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040805e MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0x4148e8u)) & 0xffu);  /* 00408062 MOV DL,byte ptr [0x4148e8] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00408068 MOV CL,byte ptr [EAX] */
    {   /* 0040806a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40806cu; recomp_jump(c, 0x40807au); return; }  /* 0040806c JE 0x40807a */
    c->eip = 0x40806cu; recomp_jump(c, 0x40806eu); return;
}
void fn_0040806e(X86 *RECOMP_CTX c) {
    {   /* 0040806e CMP CL,DL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408070u; recomp_jump(c, 0x40807au); return; }  /* 00408070 JE 0x40807a */
    c->eip = 0x408070u; recomp_jump(c, 0x408072u); return;
}
void fn_00408072(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 00408072 MOV CL,byte ptr [EAX + 0x1] */
    {   /* 00408075 INC EAX */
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
    {   /* 00408076 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408078u; recomp_jump(c, 0x40806eu); return; }  /* 00408078 JNE 0x40806e */
    c->eip = 0x408078u; recomp_jump(c, 0x40807au); return;
}
void fn_0040807a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0040807a MOV CL,byte ptr [EAX] */
    {   /* 0040807c INC EAX */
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
    {   /* 0040807d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40807fu; recomp_jump(c, 0x4080abu); return; }  /* 0040807f JE 0x4080ab */
    c->eip = 0x40807fu; recomp_jump(c, 0x408081u); return;
}
void fn_00408081(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00408081 MOV CL,byte ptr [EAX] */
    {   /* 00408083 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408085u; recomp_jump(c, 0x408094u); return; }  /* 00408085 JE 0x408094 */
    c->eip = 0x408085u; recomp_jump(c, 0x408087u); return;
}
void fn_00408087(X86 *RECOMP_CTX c) {
    {   /* 00408087 CMP CL,0x65 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40808au; recomp_jump(c, 0x408094u); return; }  /* 0040808a JE 0x408094 */
    c->eip = 0x40808au; recomp_jump(c, 0x40808cu); return;
}
void fn_0040808c(X86 *RECOMP_CTX c) {
    {   /* 0040808c CMP CL,0x45 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x45u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40808fu; recomp_jump(c, 0x408094u); return; }  /* 0040808f JE 0x408094 */
    c->eip = 0x40808fu; recomp_jump(c, 0x408091u); return;
}
void fn_00408091(X86 *RECOMP_CTX c) {
    {   /* 00408091 INC EAX */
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
    c->eip = 0x408092u; recomp_jump(c, 0x408081u); return;  /* 00408092 JMP 0x408081 */
}
void fn_00408094(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00408094 MOV ECX,EAX */
L_00408096: ;
    {   /* 00408096 DEC EAX */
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
    {   /* 00408097 CMP byte ptr [EAX],0x30 */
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
    if (c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_00408096; }  /* 0040809a JE 0x408096 */
    c->eip = 0x40809au; recomp_jump(c, 0x40809cu); return;
}
void fn_00408096(X86 *RECOMP_CTX c) {
L_00408096: ;
    {   /* 00408096 DEC EAX */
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
    {   /* 00408097 CMP byte ptr [EAX],0x30 */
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
    if (c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_00408096; }  /* 0040809a JE 0x408096 */
    c->eip = 0x40809au; recomp_jump(c, 0x40809cu); return;
}
void fn_0040809c(X86 *RECOMP_CTX c) {
    {   /* 0040809c CMP byte ptr [EAX],DL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40809eu; recomp_jump(c, 0x4080a1u); return; }  /* 0040809e JNE 0x4080a1 */
    c->eip = 0x40809eu; recomp_jump(c, 0x4080a0u); return;
}
void fn_004080a0(X86 *RECOMP_CTX c) {
    {   /* 004080a0 DEC EAX */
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
L_004080a1: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 004080a1 MOV DL,byte ptr [ECX] */
    {   /* 004080a3 INC EAX */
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
    {   /* 004080a4 INC ECX */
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
    {   /* 004080a5 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 004080a7 MOV byte ptr [EAX],DL */
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_004080a1; }  /* 004080a9 JNE 0x4080a1 */
    c->eip = 0x4080a9u; recomp_jump(c, 0x4080abu); return;
}
void fn_004080a1(X86 *RECOMP_CTX c) {
L_004080a1: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 004080a1 MOV DL,byte ptr [ECX] */
    {   /* 004080a3 INC EAX */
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
    {   /* 004080a4 INC ECX */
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
    {   /* 004080a5 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 004080a7 MOV byte ptr [EAX],DL */
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_004080a1; }  /* 004080a9 JNE 0x4080a1 */
    c->eip = 0x4080a9u; recomp_jump(c, 0x4080abu); return;
}
void fn_004080ab(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004080ab RET */
}
void fn_004080ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004080ac MOV EAX,dword ptr [ESP + 0x4] */
    fpush(c, rdf64(c->r[0]));  /* 004080b0 FLD double ptr [EAX] */
    {   /* 004080b2 FCOMP double ptr [0x4123d0] */
        fcom(c, ST(c, 0), rdf64(0x4123d0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004080b8 FNSTSW AX */
    x86_sahf(c);  /* 004080ba SAHF */
    if (c->eflags_cf) { c->eip = 0x4080bbu; recomp_jump(c, 0x4080c1u); return; }  /* 004080bb JB 0x4080c1 */
    c->eip = 0x4080bbu; recomp_jump(c, 0x4080bdu); return;
}
void fn_004080bd(X86 *RECOMP_CTX c) {
    {   /* 004080bd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080bf POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004080c0 RET */
}
void fn_004080c1(X86 *RECOMP_CTX c) {
    {   /* 004080c1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004080c3 RET */
}
void fn_004080c4(X86 *RECOMP_CTX c) {
    {   /* 004080c4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004080c5 MOV EBP,ESP */
    {   /* 004080c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080c9 CMP dword ptr [EBP + 0x8],0x0 */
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
    {   /* 004080cd PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x4080d0u; recomp_jump(c, 0x4080edu); return; }  /* 004080d0 JE 0x4080ed */
    c->eip = 0x4080d0u; recomp_jump(c, 0x4080d2u); return;
}
void fn_004080d2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff8u);  /* 004080d2 LEA EAX,dword ptr [EBP + -0x8] */
    {   /* 004080d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080d6 CALL 0x40d0d9 */
        c->r[4] -= 4; wr32(c->r[4], 0x4080dbu);
        recomp_call(c, 0x40d0d9u);
        if (c->eip != 0x4080dbu) return;
    }
    c->eip = 0x4080d6u; recomp_jump(c, 0x4080dbu); return;
}
void fn_004080db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004080db MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 004080de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004080df POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff8u));  /* 004080e0 MOV ECX,dword ptr [EBP + -0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004080e3 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 004080e5 MOV ECX,dword ptr [EBP + -0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004080e8 MOV dword ptr [EAX + 0x4],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 004080eb LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004080ec RET */
}
void fn_004080ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x10u);  /* 004080ed LEA EAX,dword ptr [EBP + 0x10] */
    {   /* 004080f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004080f1 CALL 0x40d106 */
        c->r[4] -= 4; wr32(c->r[4], 0x4080f6u);
        recomp_call(c, 0x40d106u);
        if (c->eip != 0x4080f6u) return;
    }
    c->eip = 0x4080f1u; recomp_jump(c, 0x4080f6u); return;
}
void fn_004080f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004080f6 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 004080f9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004080fa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 004080fb MOV ECX,dword ptr [EBP + 0x10] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004080fe MOV dword ptr [EAX],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408100 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408101 RET */
}
void fn_00408102(X86 *RECOMP_CTX c) {
    {   /* 00408102 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408103 MOV EBP,ESP */
    {   /* 00408105 CMP byte ptr [0x41727c],0x0 */
        uint32_t ad_ = 0x41727cu;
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
    {   /* 0040810c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040810d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x40810eu; recomp_jump(c, 0x408137u); return; }  /* 0040810e JE 0x408137 */
    c->eip = 0x40810eu; recomp_jump(c, 0x408110u); return;
}
void fn_00408110(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 00408110 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32(0x417278u);  /* 00408113 MOV EAX,dword ptr [0x417278] */
    {   /* 00408118 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0040811a MOV ESI,EAX */
    {   /* 0040811c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0040811e SETG CL */
    {   /* 00408121 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408122 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408124 CMP dword ptr [EAX],0x2d */
        uint32_t ad_ = c->r[0];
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00408127 SETE CL */
    {   /* 0040812a ADD ECX,dword ptr [EBP + 0xc] */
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
    {   /* 0040812d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040812e CALL 0x40841a */
        c->r[4] -= 4; wr32(c->r[4], 0x408133u);
        recomp_call(c, 0x40841au);
        if (c->eip != 0x408133u) return;
    }
    c->eip = 0x40812eu; recomp_jump(c, 0x408133u); return;
}
void fn_00408133(X86 *RECOMP_CTX c) {
    {   /* 00408133 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408134 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x408135u; recomp_jump(c, 0x40816fu); return;  /* 00408135 JMP 0x40816f */
}
void fn_00408137(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00408137 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040813a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040813b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 0040813c FLD double ptr [EAX] */
    {   /* 0040813e FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00408141 CALL 0x40d1aa */
        c->r[4] -= 4; wr32(c->r[4], 0x408146u);
        recomp_call(c, 0x40d1aau);
        if (c->eip != 0x408146u) return;
    }
    c->eip = 0x408141u; recomp_jump(c, 0x408146u); return;
}
void fn_00408146(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 00408146 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[6] = c->r[0];  /* 00408149 MOV ESI,EAX */
    {   /* 0040814b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0040814c MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = (c->r[3] + 0x1u);  /* 0040814f LEA EAX,dword ptr [EBX + 0x1] */
    {   /* 00408152 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408153 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408155 CMP dword ptr [ESI],0x2d */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00408158 SETE AL */
    {   /* 0040815b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040815d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 0040815f SETG CL */
    {   /* 00408162 ADD EDX,EAX */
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
    {   /* 00408164 ADD ECX,EDX */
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
    {   /* 00408166 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408167 CALL 0x40d133 */
        c->r[4] -= 4; wr32(c->r[4], 0x40816cu);
        recomp_call(c, 0x40d133u);
        if (c->eip != 0x40816cu) return;
    }
    c->eip = 0x408167u; recomp_jump(c, 0x40816cu); return;
}
void fn_0040816c(X86 *RECOMP_CTX c) {
    {   /* 0040816c ADD ESP,0x14 */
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
    {   /* 0040816f CMP dword ptr [ESI],0x2d */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00408172 MOV EAX,dword ptr [EBP + 0xc] */
    if (!c->eflags_zf) { c->eip = 0x408175u; recomp_jump(c, 0x40817bu); return; }  /* 00408175 JNE 0x40817b */
    c->eip = 0x408175u; recomp_jump(c, 0x408177u); return;
}
void fn_0040816f(X86 *RECOMP_CTX c) {
    {   /* 0040816f CMP dword ptr [ESI],0x2d */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00408172 MOV EAX,dword ptr [EBP + 0xc] */
    if (!c->eflags_zf) { c->eip = 0x408175u; recomp_jump(c, 0x40817bu); return; }  /* 00408175 JNE 0x40817b */
    c->eip = 0x408175u; recomp_jump(c, 0x408177u); return;
}
void fn_00408177(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x2du));  /* 00408177 MOV byte ptr [EAX],0x2d */
    {   /* 0040817a INC EAX */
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
    {   /* 0040817b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40817du; recomp_jump(c, 0x408193u); return; }  /* 0040817d JLE 0x408193 */
    c->eip = 0x40817du; recomp_jump(c, 0x40817fu); return;
}
void fn_0040817b(X86 *RECOMP_CTX c) {
    {   /* 0040817b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40817du; recomp_jump(c, 0x408193u); return; }  /* 0040817d JLE 0x408193 */
    c->eip = 0x40817du; recomp_jump(c, 0x40817fu); return;
}
void fn_0040817f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0040817f MOV CL,byte ptr [EAX + 0x1] */
    {   /* 00408182 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x1u);  /* 00408183 LEA EDI,dword ptr [EAX + 0x1] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00408186 MOV byte ptr [EAX],CL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x4148e8u)) & 0xffu);  /* 00408188 MOV CL,byte ptr [0x4148e8] */
    c->r[0] = c->r[7];  /* 0040818e MOV EAX,EDI */
    {   /* 00408190 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 00408191 MOV byte ptr [EAX],CL */
    {   /* 00408193 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408195 PUSH 0x4123d8 */
        uint32_t v_ = 0x4123d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040819a CMP byte ptr [0x41727c],CL */
        uint32_t ad_ = 0x41727cu;
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004081a0 SETE CL */
    {   /* 004081a3 ADD ECX,EAX */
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
    {   /* 004081a5 ADD ECX,EBX */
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
    {   /* 004081a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004081a8 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4081adu);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x4081adu) return;
    }
    c->eip = 0x4081a8u; recomp_jump(c, 0x4081adu); return;
}
void fn_00408193(X86 *RECOMP_CTX c) {
    {   /* 00408193 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408195 PUSH 0x4123d8 */
        uint32_t v_ = 0x4123d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040819a CMP byte ptr [0x41727c],CL */
        uint32_t ad_ = 0x41727cu;
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004081a0 SETE CL */
    {   /* 004081a3 ADD ECX,EAX */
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
    {   /* 004081a5 ADD ECX,EBX */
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
    {   /* 004081a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004081a8 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4081adu);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x4081adu) return;
    }
    c->eip = 0x4081a8u; recomp_jump(c, 0x4081adu); return;
}
void fn_004081ad(X86 *RECOMP_CTX c) {
    {   /* 004081ad CMP dword ptr [EBP + 0x14],0x0 */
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
    {   /* 004081b1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004081b2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = c->r[0];  /* 004081b3 MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x4081b5u; recomp_jump(c, 0x4081bau); return; }  /* 004081b5 JE 0x4081ba */
    c->eip = 0x4081b5u; recomp_jump(c, 0x4081b7u); return;
}
void fn_004081b7(X86 *RECOMP_CTX c) {
    wr8(c->r[1], (uint8_t)(0x45u));  /* 004081b7 MOV byte ptr [ECX],0x45 */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004081ba MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004081bd INC ECX */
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
    {   /* 004081be CMP byte ptr [EAX],0x30 */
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
    if (c->eflags_zf) { c->eip = 0x4081c1u; recomp_jump(c, 0x4081ffu); return; }  /* 004081c1 JE 0x4081ff */
    c->eip = 0x4081c1u; recomp_jump(c, 0x4081c3u); return;
}
void fn_004081ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004081ba MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004081bd INC ECX */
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
    {   /* 004081be CMP byte ptr [EAX],0x30 */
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
    if (c->eflags_zf) { c->eip = 0x4081c1u; recomp_jump(c, 0x4081ffu); return; }  /* 004081c1 JE 0x4081ff */
    c->eip = 0x4081c1u; recomp_jump(c, 0x4081c3u); return;
}
void fn_004081c3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 004081c3 MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 004081c6 DEC EBX */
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
    if (!c->eflags_sf) { c->eip = 0x4081c7u; recomp_jump(c, 0x4081ceu); return; }  /* 004081c7 JNS 0x4081ce */
    c->eip = 0x4081c7u; recomp_jump(c, 0x4081c9u); return;
}
void fn_004081c9(X86 *RECOMP_CTX c) {
    {   /* 004081c9 NEG EBX */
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
    wr8(c->r[1], (uint8_t)(0x2du));  /* 004081cb MOV byte ptr [ECX],0x2d */
    {   /* 004081ce INC ECX */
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
    {   /* 004081cf CMP EBX,0x64 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4081d2u; recomp_jump(c, 0x4081e5u); return; }  /* 004081d2 JL 0x4081e5 */
    c->eip = 0x4081d2u; recomp_jump(c, 0x4081d4u); return;
}
void fn_004081ce(X86 *RECOMP_CTX c) {
    {   /* 004081ce INC ECX */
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
    {   /* 004081cf CMP EBX,0x64 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4081d2u; recomp_jump(c, 0x4081e5u); return; }  /* 004081d2 JL 0x4081e5 */
    c->eip = 0x4081d2u; recomp_jump(c, 0x4081d4u); return;
}
void fn_004081d4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 004081d4 MOV EAX,EBX */
    {   /* 004081d6 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004081d8 CDQ */
    {   /* 004081d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    idiv32(c, (uint32_t)(c->r[6]), 0x4081dau);  /* 004081da IDIV ESI */
    {   /* 004081dc ADD byte ptr [ECX],AL */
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
    c->r[0] = c->r[3];  /* 004081de MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004081e0 CDQ */
    idiv32(c, (uint32_t)(c->r[6]), 0x4081e1u);  /* 004081e1 IDIV ESI */
    c->r[3] = c->r[2];  /* 004081e3 MOV EBX,EDX */
    {   /* 004081e5 INC ECX */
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
    {   /* 004081e6 CMP EBX,0xa */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4081e9u; recomp_jump(c, 0x4081fcu); return; }  /* 004081e9 JL 0x4081fc */
    c->eip = 0x4081e9u; recomp_jump(c, 0x4081ebu); return;
}
void fn_004081e5(X86 *RECOMP_CTX c) {
    {   /* 004081e5 INC ECX */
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
    {   /* 004081e6 CMP EBX,0xa */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4081e9u; recomp_jump(c, 0x4081fcu); return; }  /* 004081e9 JL 0x4081fc */
    c->eip = 0x4081e9u; recomp_jump(c, 0x4081ebu); return;
}
void fn_004081eb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 004081eb MOV EAX,EBX */
    {   /* 004081ed PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004081ef CDQ */
    {   /* 004081f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    idiv32(c, (uint32_t)(c->r[6]), 0x4081f1u);  /* 004081f1 IDIV ESI */
    {   /* 004081f3 ADD byte ptr [ECX],AL */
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
    c->r[0] = c->r[3];  /* 004081f5 MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004081f7 CDQ */
    idiv32(c, (uint32_t)(c->r[6]), 0x4081f8u);  /* 004081f8 IDIV ESI */
    c->r[3] = c->r[2];  /* 004081fa MOV EBX,EDX */
    {   /* 004081fc ADD byte ptr [ECX + 0x1],BL */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004081ff MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00408202 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408203 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00408204 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408205 RET */
}
void fn_004081fc(X86 *RECOMP_CTX c) {
    {   /* 004081fc ADD byte ptr [ECX + 0x1],BL */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004081ff MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00408202 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408203 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00408204 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408205 RET */
}
void fn_004081ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004081ff MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00408202 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408203 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00408204 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408205 RET */
}
void fn_00408206(X86 *RECOMP_CTX c) {
    {   /* 00408206 CMP byte ptr [0x41727c],0x0 */
        uint32_t ad_ = 0x41727cu;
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
    {   /* 0040820d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040820e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0040820f MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 00408213 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408214 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x408215u; recomp_jump(c, 0x408241u); return; }  /* 00408215 JE 0x408241 */
    c->eip = 0x408215u; recomp_jump(c, 0x408217u); return;
}
void fn_00408217(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417280u);  /* 00408217 MOV EAX,dword ptr [0x417280] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0040821c MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32(0x417278u);  /* 00408220 MOV ESI,dword ptr [0x417278] */
    {   /* 00408226 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x408228u; recomp_jump(c, 0x408271u); return; }  /* 00408228 JNE 0x408271 */
    c->eip = 0x408228u; recomp_jump(c, 0x40822au); return;
}
void fn_0040822a(X86 *RECOMP_CTX c) {
    {   /* 0040822a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040822c CMP dword ptr [ESI],0x2d */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0040822f SETE CL */
    {   /* 00408232 ADD ECX,EAX */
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
    {   /* 00408234 ADD ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    c->r[0] = c->r[1];  /* 00408236 MOV EAX,ECX */
    wr8(c->r[0], (uint8_t)(0x30u));  /* 00408238 MOV byte ptr [EAX],0x30 */
    {   /* 0040823b AND byte ptr [EAX + 0x1],0x0 */
        uint32_t ad_ = (c->r[0] + 0x1u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40823fu; recomp_jump(c, 0x408271u); return;  /* 0040823f JMP 0x408271 */
}
void fn_00408241(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00408241 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00408245 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408246 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 00408247 FLD double ptr [EAX] */
    {   /* 00408249 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0040824c CALL 0x40d1aa */
        c->r[4] -= 4; wr32(c->r[4], 0x408251u);
        recomp_call(c, 0x40d1aau);
        if (c->eip != 0x408251u) return;
    }
    c->eip = 0x40824cu; recomp_jump(c, 0x408251u); return;
}
void fn_00408251(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 00408251 MOV EBX,dword ptr [ESP + 0x24] */
    c->r[6] = c->r[0];  /* 00408255 MOV ESI,EAX */
    {   /* 00408257 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00408258 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0040825b ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0040825d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040825e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408260 CMP dword ptr [ESI],0x2d */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00408263 SETE AL */
    {   /* 00408266 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 00408268 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408269 CALL 0x40d133 */
        c->r[4] -= 4; wr32(c->r[4], 0x40826eu);
        recomp_call(c, 0x40d133u);
        if (c->eip != 0x40826eu) return;
    }
    c->eip = 0x408269u; recomp_jump(c, 0x40826eu); return;
}
void fn_0040826e(X86 *RECOMP_CTX c) {
    {   /* 0040826e ADD ESP,0x14 */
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
    {   /* 00408271 CMP dword ptr [ESI],0x2d */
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
    c->r[7] = c->r[5];  /* 00408274 MOV EDI,EBP */
    if (!c->eflags_zf) { c->eip = 0x408276u; recomp_jump(c, 0x40827fu); return; }  /* 00408276 JNE 0x40827f */
    c->eip = 0x408276u; recomp_jump(c, 0x408278u); return;
}
void fn_00408271(X86 *RECOMP_CTX c) {
    {   /* 00408271 CMP dword ptr [ESI],0x2d */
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
    c->r[7] = c->r[5];  /* 00408274 MOV EDI,EBP */
    if (!c->eflags_zf) { c->eip = 0x408276u; recomp_jump(c, 0x40827fu); return; }  /* 00408276 JNE 0x40827f */
    c->eip = 0x408276u; recomp_jump(c, 0x408278u); return;
}
void fn_00408278(X86 *RECOMP_CTX c) {
    wr8(c->r[5], (uint8_t)(0x2du));  /* 00408278 MOV byte ptr [EBP],0x2d */
    c->r[7] = (c->r[5] + 0x1u);  /* 0040827c LEA EDI,dword ptr [EBP + 0x1] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0040827f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00408282 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x408284u; recomp_jump(c, 0x408296u); return; }  /* 00408284 JG 0x408296 */
    c->eip = 0x408284u; recomp_jump(c, 0x408286u); return;
}
void fn_0040827f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0040827f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00408282 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x408284u; recomp_jump(c, 0x408296u); return; }  /* 00408284 JG 0x408296 */
    c->eip = 0x408284u; recomp_jump(c, 0x408286u); return;
}
void fn_00408286(X86 *RECOMP_CTX c) {
    {   /* 00408286 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408288 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408289 CALL 0x40841a */
        c->r[4] -= 4; wr32(c->r[4], 0x40828eu);
        recomp_call(c, 0x40841au);
        if (c->eip != 0x40828eu) return;
    }
    c->eip = 0x408289u; recomp_jump(c, 0x40828eu); return;
}
void fn_0040828e(X86 *RECOMP_CTX c) {
    {   /* 0040828e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8(c->r[7], (uint8_t)(0x30u));  /* 0040828f MOV byte ptr [EDI],0x30 */
    {   /* 00408292 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408293 INC EDI */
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
    c->eip = 0x408294u; recomp_jump(c, 0x408298u); return;  /* 00408294 JMP 0x408298 */
}
void fn_00408296(X86 *RECOMP_CTX c) {
    {   /* 00408296 ADD EDI,EAX */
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
    {   /* 00408298 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40829au; recomp_jump(c, 0x4082ddu); return; }  /* 0040829a JLE 0x4082dd */
    c->eip = 0x40829au; recomp_jump(c, 0x40829cu); return;
}
void fn_00408298(X86 *RECOMP_CTX c) {
    {   /* 00408298 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40829au; recomp_jump(c, 0x4082ddu); return; }  /* 0040829a JLE 0x4082dd */
    c->eip = 0x40829au; recomp_jump(c, 0x40829cu); return;
}
void fn_0040829c(X86 *RECOMP_CTX c) {
    {   /* 0040829c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040829e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040829f CALL 0x40841a */
        c->r[4] -= 4; wr32(c->r[4], 0x4082a4u);
        recomp_call(c, 0x40841au);
        if (c->eip != 0x4082a4u) return;
    }
    c->eip = 0x40829fu; recomp_jump(c, 0x4082a4u); return;
}
void fn_004082a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0x4148e8u)) & 0xffu);  /* 004082a4 MOV AL,byte ptr [0x4148e8] */
    {   /* 004082a9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8(c->r[7], (uint8_t)((uint8_t)c->r[0]));  /* 004082aa MOV byte ptr [EDI],AL */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004082ac MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004082af INC EDI */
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
    {   /* 004082b0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004082b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4082b3u; recomp_jump(c, 0x4082ddu); return; }  /* 004082b3 JGE 0x4082dd */
    c->eip = 0x4082b3u; recomp_jump(c, 0x4082b5u); return;
}
void fn_004082b5(X86 *RECOMP_CTX c) {
    {   /* 004082b5 CMP byte ptr [0x41727c],0x0 */
        uint32_t ad_ = 0x41727cu;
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
    if (c->eflags_zf) { c->eip = 0x4082bcu; recomp_jump(c, 0x4082c2u); return; }  /* 004082bc JE 0x4082c2 */
    c->eip = 0x4082bcu; recomp_jump(c, 0x4082beu); return;
}
void fn_004082be(X86 *RECOMP_CTX c) {
    {   /* 004082be NEG ESI */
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
    c->eip = 0x4082c0u; recomp_jump(c, 0x4082c8u); return;  /* 004082c0 JMP 0x4082c8 */
}
void fn_004082c2(X86 *RECOMP_CTX c) {
    {   /* 004082c2 NEG ESI */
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
    {   /* 004082c4 CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4082c6u; recomp_jump(c, 0x4082cau); return; }  /* 004082c6 JL 0x4082ca */
    c->eip = 0x4082c6u; recomp_jump(c, 0x4082c8u); return;
}
void fn_004082c8(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[6];  /* 004082c8 MOV EBX,ESI */
    {   /* 004082ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082cc CALL 0x40841a */
        c->r[4] -= 4; wr32(c->r[4], 0x4082d1u);
        recomp_call(c, 0x40841au);
        if (c->eip != 0x4082d1u) return;
    }
    c->eip = 0x4082ccu; recomp_jump(c, 0x4082d1u); return;
}
void fn_004082ca(X86 *RECOMP_CTX c) {
    {   /* 004082ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082cc CALL 0x40841a */
        c->r[4] -= 4; wr32(c->r[4], 0x4082d1u);
        recomp_call(c, 0x40841au);
        if (c->eip != 0x4082d1u) return;
    }
    c->eip = 0x4082ccu; recomp_jump(c, 0x4082d1u); return;
}
void fn_004082d1(X86 *RECOMP_CTX c) {
    {   /* 004082d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082d2 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082d5 CALL 0x40d2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4082dau);
        recomp_call(c, 0x40d2d0u);
        if (c->eip != 0x4082dau) return;
    }
    c->eip = 0x4082d5u; recomp_jump(c, 0x4082dau); return;
}
void fn_004082da(X86 *RECOMP_CTX c) {
    {   /* 004082da ADD ESP,0x14 */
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
    {   /* 004082dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 004082de MOV EAX,EBP */
    {   /* 004082e0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004082e1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004082e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004082e3 RET */
}
void fn_004082dd(X86 *RECOMP_CTX c) {
    {   /* 004082dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 004082de MOV EAX,EBP */
    {   /* 004082e0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004082e1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004082e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004082e3 RET */
}
void fn_004082e4(X86 *RECOMP_CTX c) {
    {   /* 004082e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004082e5 MOV EBP,ESP */
    {   /* 004082e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004082ea MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 004082ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004082ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[7]));  /* 004082ef FLD double ptr [EDI] */
    {   /* 004082f1 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004082f4 CALL 0x40d1aa */
        c->r[4] -= 4; wr32(c->r[4], 0x4082f9u);
        recomp_call(c, 0x40d1aau);
        if (c->eip != 0x4082f9u) return;
    }
    c->eip = 0x4082f4u; recomp_jump(c, 0x4082f9u); return;
}
void fn_004082f9(X86 *RECOMP_CTX c) {
    wr32(0x417278u, (uint32_t)(c->r[0]));  /* 004082f9 MOV dword ptr [0x417278],EAX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004082fe MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 00408301 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 00408302 MOV EBX,dword ptr [EBP + 0x10] */
    wr32(0x417280u, (uint32_t)(c->r[1]));  /* 00408305 MOV dword ptr [0x417280],ECX */
    {   /* 0040830b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040830d CMP dword ptr [EAX],0x2d */
        uint32_t ad_ = c->r[0];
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
    {   /* 00408310 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408311 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00408312 SETE CL */
    {   /* 00408315 ADD ECX,dword ptr [EBP + 0xc] */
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
    c->r[6] = c->r[1];  /* 00408318 MOV ESI,ECX */
    {   /* 0040831a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040831b CALL 0x40d133 */
        c->r[4] -= 4; wr32(c->r[4], 0x408320u);
        recomp_call(c, 0x40d133u);
        if (c->eip != 0x408320u) return;
    }
    c->eip = 0x40831bu; recomp_jump(c, 0x408320u); return;
}
void fn_00408320(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417278u);  /* 00408320 MOV EAX,dword ptr [0x417278] */
    {   /* 00408325 ADD ESP,0x14 */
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
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00408328 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0040832b DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040832c CMP dword ptr [0x417280],ECX */
        uint32_t ad_ = 0x417280u;
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 00408332 SETL CL */
    wr8(0x417284u, (uint8_t)((uint8_t)c->r[1]));  /* 00408335 MOV byte ptr [0x417284],CL */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0040833b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0040833e DEC EAX */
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
    {   /* 0040833f CMP EAX,-0x4 */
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
    wr32(0x417280u, (uint32_t)(c->r[0]));  /* 00408342 MOV dword ptr [0x417280],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x408347u; recomp_jump(c, 0x40836au); return; }  /* 00408347 JL 0x40836a */
    c->eip = 0x408347u; recomp_jump(c, 0x408349u); return;
}
void fn_00408349(X86 *RECOMP_CTX c) {
    {   /* 00408349 CMP EAX,EBX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40834bu; recomp_jump(c, 0x40836au); return; }  /* 0040834b JGE 0x40836a */
    c->eip = 0x40834bu; recomp_jump(c, 0x40834du); return;
}
void fn_0040834d(X86 *RECOMP_CTX c) {
    {   /* 0040834d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40834fu; recomp_jump(c, 0x40835bu); return; }  /* 0040834f JE 0x40835b */
    c->eip = 0x40834fu; recomp_jump(c, 0x408351u); return;
}
void fn_00408351(X86 *RECOMP_CTX c) {
L_00408351: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 00408351 MOV AL,byte ptr [ESI] */
    {   /* 00408353 INC ESI */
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
    {   /* 00408354 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_00408351; }  /* 00408356 JNE 0x408351 */
    c->eip = 0x408356u; recomp_jump(c, 0x408358u); return;
}
void fn_00408358(X86 *RECOMP_CTX c) {
    {   /* 00408358 AND byte ptr [ESI + -0x2],AL */
        uint32_t ad_ = (c->r[6] + 0xfffffffeu);
        uint32_t r_ = (rd8(ad_) & (uint8_t)c->r[0]) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040835b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040835c PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040835f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408360 CALL 0x4083a6 */
        c->r[4] -= 4; wr32(c->r[4], 0x408365u);
        recomp_call(c, 0x4083a6u);
        if (c->eip != 0x408365u) return;
    }
    c->eip = 0x408360u; recomp_jump(c, 0x408365u); return;
}
void fn_0040835b(X86 *RECOMP_CTX c) {
    {   /* 0040835b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040835c PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040835f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408360 CALL 0x4083a6 */
        c->r[4] -= 4; wr32(c->r[4], 0x408365u);
        recomp_call(c, 0x4083a6u);
        if (c->eip != 0x408365u) return;
    }
    c->eip = 0x408360u; recomp_jump(c, 0x408365u); return;
}
void fn_00408365(X86 *RECOMP_CTX c) {
    {   /* 00408365 ADD ESP,0xc */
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
    c->eip = 0x408368u; recomp_jump(c, 0x40837au); return;  /* 00408368 JMP 0x40837a */
}
void fn_0040836a(X86 *RECOMP_CTX c) {
    {   /* 0040836a PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040836d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040836e PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408371 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408372 CALL 0x40837f */
        c->r[4] -= 4; wr32(c->r[4], 0x408377u);
        recomp_call(c, 0x40837fu);
        if (c->eip != 0x408377u) return;
    }
    c->eip = 0x408372u; recomp_jump(c, 0x408377u); return;
}
void fn_00408377(X86 *RECOMP_CTX c) {
    {   /* 00408377 ADD ESP,0x10 */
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
    {   /* 0040837a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040837b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040837c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040837d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040837e RET */
}
void fn_0040837a(X86 *RECOMP_CTX c) {
    {   /* 0040837a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040837b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040837c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040837d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040837e RET */
}
void fn_0040837f(X86 *RECOMP_CTX c) {
    {   /* 0040837f PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0x41727cu, (uint8_t)(0x1u));  /* 00408383 MOV byte ptr [0x41727c],0x1 */
    {   /* 0040838a PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040838e PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408392 PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408396 CALL 0x408102 */
        c->r[4] -= 4; wr32(c->r[4], 0x40839bu);
        recomp_call(c, 0x408102u);
        if (c->eip != 0x40839bu) return;
    }
    c->eip = 0x408396u; recomp_jump(c, 0x40839bu); return;
}
void fn_0040839b(X86 *RECOMP_CTX c) {
    {   /* 0040839b AND byte ptr [0x41727c],0x0 */
        uint32_t ad_ = 0x41727cu;
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004083a2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004083a5 RET */
}
void fn_004083a6(X86 *RECOMP_CTX c) {
    {   /* 004083a6 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0x41727cu, (uint8_t)(0x1u));  /* 004083aa MOV byte ptr [0x41727c],0x1 */
    {   /* 004083b1 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083b5 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083b9 CALL 0x408206 */
        c->r[4] -= 4; wr32(c->r[4], 0x4083beu);
        recomp_call(c, 0x408206u);
        if (c->eip != 0x4083beu) return;
    }
    c->eip = 0x4083b9u; recomp_jump(c, 0x4083beu); return;
}
void fn_004083be(X86 *RECOMP_CTX c) {
    {   /* 004083be AND byte ptr [0x41727c],0x0 */
        uint32_t ad_ = 0x41727cu;
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004083c5 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004083c8 RET */
}
void fn_004083c9(X86 *RECOMP_CTX c) {
    {   /* 004083c9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004083ca MOV EBP,ESP */
    {   /* 004083cc CMP dword ptr [EBP + 0x10],0x65 */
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
    if (c->eflags_zf) { c->eip = 0x4083d0u; recomp_jump(c, 0x408404u); return; }  /* 004083d0 JE 0x408404 */
    c->eip = 0x4083d0u; recomp_jump(c, 0x4083d2u); return;
}
void fn_004083d2(X86 *RECOMP_CTX c) {
    {   /* 004083d2 CMP dword ptr [EBP + 0x10],0x45 */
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
    if (c->eflags_zf) { c->eip = 0x4083d6u; recomp_jump(c, 0x408404u); return; }  /* 004083d6 JE 0x408404 */
    c->eip = 0x4083d6u; recomp_jump(c, 0x4083d8u); return;
}
void fn_004083d8(X86 *RECOMP_CTX c) {
    {   /* 004083d8 CMP dword ptr [EBP + 0x10],0x66 */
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
    if (!c->eflags_zf) { c->eip = 0x4083dcu; recomp_jump(c, 0x4083f1u); return; }  /* 004083dc JNE 0x4083f1 */
    c->eip = 0x4083dcu; recomp_jump(c, 0x4083deu); return;
}
void fn_004083de(X86 *RECOMP_CTX c) {
    {   /* 004083de PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083e1 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083e4 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083e7 CALL 0x408206 */
        c->r[4] -= 4; wr32(c->r[4], 0x4083ecu);
        recomp_call(c, 0x408206u);
        if (c->eip != 0x4083ecu) return;
    }
    c->eip = 0x4083e7u; recomp_jump(c, 0x4083ecu); return;
}
void fn_004083ec(X86 *RECOMP_CTX c) {
    {   /* 004083ec ADD ESP,0xc */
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
    {   /* 004083ef POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004083f0 RET */
}
void fn_004083f1(X86 *RECOMP_CTX c) {
    {   /* 004083f1 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083f4 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083f7 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083fa PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004083fd CALL 0x4082e4 */
        c->r[4] -= 4; wr32(c->r[4], 0x408402u);
        recomp_call(c, 0x4082e4u);
        if (c->eip != 0x408402u) return;
    }
    c->eip = 0x4083fdu; recomp_jump(c, 0x408402u); return;
}
void fn_00408402(X86 *RECOMP_CTX c) {
    c->eip = 0x408402u; recomp_jump(c, 0x408415u); return;  /* 00408402 JMP 0x408415 */
}
void fn_00408404(X86 *RECOMP_CTX c) {
    {   /* 00408404 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408407 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040840a PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040840d PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408410 CALL 0x408102 */
        c->r[4] -= 4; wr32(c->r[4], 0x408415u);
        recomp_call(c, 0x408102u);
        if (c->eip != 0x408415u) return;
    }
    c->eip = 0x408410u; recomp_jump(c, 0x408415u); return;
}
void fn_00408415(X86 *RECOMP_CTX c) {
    {   /* 00408415 ADD ESP,0x10 */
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
    {   /* 00408418 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408419 RET */
}
void fn_0040841a(X86 *RECOMP_CTX c) {
    {   /* 0040841a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0040841b MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0040841f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408421u; recomp_jump(c, 0x40843du); return; }  /* 00408421 JE 0x40843d */
    c->eip = 0x408421u; recomp_jump(c, 0x408423u); return;
}
void fn_00408423(X86 *RECOMP_CTX c) {
    {   /* 00408423 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00408424 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00408428 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408429 CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40842eu);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40842eu) return;
    }
    c->eip = 0x408429u; recomp_jump(c, 0x40842eu); return;
}
void fn_0040842e(X86 *RECOMP_CTX c) {
    {   /* 0040842e INC EAX */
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
    {   /* 0040842f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408430 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408431 ADD ESI,EDI */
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
    {   /* 00408433 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408434 CALL 0x4068c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408439u);
        recomp_call(c, 0x4068c0u);
        if (c->eip != 0x408439u) return;
    }
    c->eip = 0x408434u; recomp_jump(c, 0x408439u); return;
}
void fn_00408439(X86 *RECOMP_CTX c) {
    {   /* 00408439 ADD ESP,0x10 */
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
    {   /* 0040843c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040843d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040843e RET */
}
void fn_0040843d(X86 *RECOMP_CTX c) {
    {   /* 0040843d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040843e RET */
}
void fn_0040843f(X86 *RECOMP_CTX c) {
    {   /* 0040843f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408440 MOV EBP,ESP */
    {   /* 00408442 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x18u));  /* 00408443 MOV ESI,dword ptr [EBP + 0x18] */
    {   /* 00408446 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x19930520u;  /* 00408447 MOV EDI,0x19930520 */
    {   /* 0040844c CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x40844eu; recomp_jump(c, 0x408455u); return; }  /* 0040844e JE 0x408455 */
    c->eip = 0x40844eu; recomp_jump(c, 0x408450u); return;
}
void fn_00408450(X86 *RECOMP_CTX c) {
    {   /* 00408450 CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x408455u);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x408455u) return;
    }
    c->eip = 0x408450u; recomp_jump(c, 0x408455u); return;
}
void fn_00408455(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00408455 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00408458 TEST byte ptr [EAX + 0x4],0x66 */
        uint32_t r_ = (rd8((c->r[0] + 0x4u)) & 0x66u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40845cu; recomp_jump(c, 0x40847du); return; }  /* 0040845c JE 0x40847d */
    c->eip = 0x40845cu; recomp_jump(c, 0x40845eu); return;
}
void fn_0040845e(X86 *RECOMP_CTX c) {
    {   /* 0040845e CMP dword ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x408462u; recomp_jump(c, 0x4084d3u); return; }  /* 00408462 JE 0x4084d3 */
    c->eip = 0x408462u; recomp_jump(c, 0x408464u); return;
}
void fn_00408464(X86 *RECOMP_CTX c) {
    {   /* 00408464 CMP dword ptr [EBP + 0x1c],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x408468u; recomp_jump(c, 0x4084d3u); return; }  /* 00408468 JNE 0x4084d3 */
    c->eip = 0x408468u; recomp_jump(c, 0x40846au); return;
}
void fn_0040846a(X86 *RECOMP_CTX c) {
    {   /* 0040846a PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040846c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040846d PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408470 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408473 CALL 0x408786 */
        c->r[4] -= 4; wr32(c->r[4], 0x408478u);
        recomp_call(c, 0x408786u);
        if (c->eip != 0x408478u) return;
    }
    c->eip = 0x408473u; recomp_jump(c, 0x408478u); return;
}
void fn_00408478(X86 *RECOMP_CTX c) {
    {   /* 00408478 ADD ESP,0x10 */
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
    c->eip = 0x40847bu; recomp_jump(c, 0x4084d3u); return;  /* 0040847b JMP 0x4084d3 */
}
void fn_0040847d(X86 *RECOMP_CTX c) {
    {   /* 0040847d CMP dword ptr [ESI + 0xc],0x0 */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x408481u; recomp_jump(c, 0x4084d3u); return; }  /* 00408481 JE 0x4084d3 */
    c->eip = 0x408481u; recomp_jump(c, 0x408483u); return;
}
void fn_00408483(X86 *RECOMP_CTX c) {
    {   /* 00408483 CMP dword ptr [EAX],0xe06d7363 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0xe06d7363u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408489u; recomp_jump(c, 0x4084b7u); return; }  /* 00408489 JNE 0x4084b7 */
    c->eip = 0x408489u; recomp_jump(c, 0x40848bu); return;
}
void fn_0040848b(X86 *RECOMP_CTX c) {
    {   /* 0040848b CMP dword ptr [EAX + 0x14],EDI */
        uint32_t ad_ = (c->r[0] + 0x14u);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40848eu; recomp_jump(c, 0x4084b7u); return; }  /* 0040848e JBE 0x4084b7 */
    c->eip = 0x40848eu; recomp_jump(c, 0x408490u); return;
}
void fn_00408490(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 00408490 MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00408493 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 00408496 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408498u; recomp_jump(c, 0x4084b7u); return; }  /* 00408498 JE 0x4084b7 */
    c->eip = 0x408498u; recomp_jump(c, 0x40849au); return;
}
void fn_0040849a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[5] + 0x24u)));  /* 0040849a MOVZX EDX,byte ptr [EBP + 0x24] */
    {   /* 0040849e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040849f PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084a2 PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084a6 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084a9 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084ac PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084b0 CALL ECX */
        uint32_t t_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], 0x4084b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4084b2u) return;
    }
    c->eip = 0x4084b0u; recomp_jump(c, 0x4084b2u); return;
}
void fn_004084b2(X86 *RECOMP_CTX c) {
    {   /* 004084b2 ADD ESP,0x20 */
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
    c->eip = 0x4084b5u; recomp_jump(c, 0x4084d6u); return;  /* 004084b5 JMP 0x4084d6 */
}
void fn_004084b7(X86 *RECOMP_CTX c) {
    {   /* 004084b7 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084ba PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084bd PUSH dword ptr [EBP + 0x24] */
        uint32_t v_ = rd32((c->r[5] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084c1 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084c4 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084c7 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084cb CALL 0x4084da */
        c->r[4] -= 4; wr32(c->r[4], 0x4084d0u);
        recomp_call(c, 0x4084dau);
        if (c->eip != 0x4084d0u) return;
    }
    c->eip = 0x4084cbu; recomp_jump(c, 0x4084d0u); return;
}
void fn_004084d0(X86 *RECOMP_CTX c) {
    {   /* 004084d0 ADD ESP,0x20 */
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
    {   /* 004084d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084d5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 004084d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004084d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004084d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004084d9 RET */
}
void fn_004084d3(X86 *RECOMP_CTX c) {
    {   /* 004084d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004084d5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 004084d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004084d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004084d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004084d9 RET */
}
void fn_004084d6(X86 *RECOMP_CTX c) {
    {   /* 004084d6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004084d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004084d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004084d9 RET */
}
void fn_004084da(X86 *RECOMP_CTX c) {
    {   /* 004084da PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004084db MOV EBP,ESP */
    {   /* 004084dd SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 004084e0 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 004084e3 AND byte ptr [EBP + -0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004084e7 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004084ea CMP EAX,-0x1 */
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
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 004084ed MOV dword ptr [EBP + -0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4084f0u; recomp_jump(c, 0x4084fau); return; }  /* 004084f0 JL 0x4084fa */
    c->eip = 0x4084f0u; recomp_jump(c, 0x4084f2u); return;
}
void fn_004084f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 004084f2 MOV ECX,dword ptr [EBP + 0x18] */
    {   /* 004084f5 CMP EAX,dword ptr [ECX + 0x4] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4084f8u; recomp_jump(c, 0x4084ffu); return; }  /* 004084f8 JL 0x4084ff */
    c->eip = 0x4084f8u; recomp_jump(c, 0x4084fau); return;
}
void fn_004084fa(X86 *RECOMP_CTX c) {
    {   /* 004084fa CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x4084ffu);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x4084ffu) return;
    }
    c->eip = 0x4084fau; recomp_jump(c, 0x4084ffu); return;
}
void fn_004084ff(X86 *RECOMP_CTX c) {
    {   /* 004084ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408500 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00408501 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[3] = 0xe06d7363u;  /* 00408504 MOV EBX,0xe06d7363 */
    {   /* 00408509 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x19930520u;  /* 0040850a MOV EDI,0x19930520 */
    {   /* 0040850f CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x408511u; recomp_jump(c, 0x408656u); return; }  /* 00408511 JNE 0x408656 */
    c->eip = 0x408511u; recomp_jump(c, 0x408517u); return;
}
void fn_00408517(X86 *RECOMP_CTX c) {
    {   /* 00408517 CMP dword ptr [ESI + 0x10],0x3 */
        uint32_t ad_ = (c->r[6] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40851bu; recomp_jump(c, 0x408573u); return; }  /* 0040851b JNE 0x408573 */
    c->eip = 0x40851bu; recomp_jump(c, 0x40851du); return;
}
void fn_0040851d(X86 *RECOMP_CTX c) {
    {   /* 0040851d CMP dword ptr [ESI + 0x14],EDI */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x408520u; recomp_jump(c, 0x408573u); return; }  /* 00408520 JNE 0x408573 */
    c->eip = 0x408520u; recomp_jump(c, 0x408522u); return;
}
void fn_00408522(X86 *RECOMP_CTX c) {
    {   /* 00408522 CMP dword ptr [ESI + 0x1c],0x0 */
        uint32_t ad_ = (c->r[6] + 0x1cu);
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
    if (!c->eflags_zf) { c->eip = 0x408526u; recomp_jump(c, 0x408573u); return; }  /* 00408526 JNE 0x408573 */
    c->eip = 0x408526u; recomp_jump(c, 0x408528u); return;
}
void fn_00408528(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x417288u);  /* 00408528 MOV ESI,dword ptr [0x417288] */
    {   /* 0040852e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408530u; recomp_jump(c, 0x408651u); return; }  /* 00408530 JE 0x408651 */
    c->eip = 0x408530u; recomp_jump(c, 0x408536u); return;
}
void fn_00408536(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x41728cu);  /* 00408536 MOV EAX,dword ptr [0x41728c] */
    {   /* 0040853b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040853d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0040853e MOV dword ptr [EBP + 0x10],EAX */
    wr8((c->r[5] + 0xffffffecu), (uint8_t)(0x1u));  /* 00408541 MOV byte ptr [EBP + -0x14],0x1 */
    {   /* 00408545 CALL 0x40d395 */
        c->r[4] -= 4; wr32(c->r[4], 0x40854au);
        recomp_call(c, 0x40d395u);
        if (c->eip != 0x40854au) return;
    }
    c->eip = 0x408545u; recomp_jump(c, 0x40854au); return;
}
void fn_0040854a(X86 *RECOMP_CTX c) {
    {   /* 0040854a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040854b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040854d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40854eu; recomp_jump(c, 0x408555u); return; }  /* 0040854e JNE 0x408555 */
    c->eip = 0x40854eu; recomp_jump(c, 0x408550u); return;
}
void fn_00408550(X86 *RECOMP_CTX c) {
    {   /* 00408550 CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x408555u);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x408555u) return;
    }
    c->eip = 0x408550u; recomp_jump(c, 0x408555u); return;
}
void fn_00408555(X86 *RECOMP_CTX c) {
    {   /* 00408555 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x408557u; recomp_jump(c, 0x408656u); return; }  /* 00408557 JNE 0x408656 */
    c->eip = 0x408557u; recomp_jump(c, 0x40855du); return;
}
void fn_0040855d(X86 *RECOMP_CTX c) {
    {   /* 0040855d CMP dword ptr [ESI + 0x10],0x3 */
        uint32_t ad_ = (c->r[6] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408561u; recomp_jump(c, 0x408573u); return; }  /* 00408561 JNE 0x408573 */
    c->eip = 0x408561u; recomp_jump(c, 0x408563u); return;
}
void fn_00408563(X86 *RECOMP_CTX c) {
    {   /* 00408563 CMP dword ptr [ESI + 0x14],EDI */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x408566u; recomp_jump(c, 0x408573u); return; }  /* 00408566 JNE 0x408573 */
    c->eip = 0x408566u; recomp_jump(c, 0x408568u); return;
}
void fn_00408568(X86 *RECOMP_CTX c) {
    {   /* 00408568 CMP dword ptr [ESI + 0x1c],0x0 */
        uint32_t ad_ = (c->r[6] + 0x1cu);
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
    if (!c->eflags_zf) { c->eip = 0x40856cu; recomp_jump(c, 0x408573u); return; }  /* 0040856c JNE 0x408573 */
    c->eip = 0x40856cu; recomp_jump(c, 0x40856eu); return;
}
void fn_0040856e(X86 *RECOMP_CTX c) {
    {   /* 0040856e CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x408573u);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x408573u) return;
    }
    c->eip = 0x40856eu; recomp_jump(c, 0x408573u); return;
}
void fn_00408573(X86 *RECOMP_CTX c) {
    {   /* 00408573 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x408575u; recomp_jump(c, 0x408656u); return; }  /* 00408575 JNE 0x408656 */
    c->eip = 0x408575u; recomp_jump(c, 0x40857bu); return;
}
void fn_0040857b(X86 *RECOMP_CTX c) {
    {   /* 0040857b CMP dword ptr [ESI + 0x10],0x3 */
        uint32_t ad_ = (c->r[6] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40857fu; recomp_jump(c, 0x408656u); return; }  /* 0040857f JNE 0x408656 */
    c->eip = 0x40857fu; recomp_jump(c, 0x408585u); return;
}
void fn_00408585(X86 *RECOMP_CTX c) {
    {   /* 00408585 CMP dword ptr [ESI + 0x14],EDI */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x408588u; recomp_jump(c, 0x408656u); return; }  /* 00408588 JNE 0x408656 */
    c->eip = 0x408588u; recomp_jump(c, 0x40858eu); return;
}
void fn_0040858e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xfffffff0u));  /* 0040858e MOV EDI,dword ptr [EBP + -0x10] */
    c->r[0] = (c->r[5] + 0xffffffe8u);  /* 00408591 LEA EAX,dword ptr [EBP + -0x18] */
    {   /* 00408594 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffffcu);  /* 00408595 LEA EAX,dword ptr [EBP + -0x4] */
    {   /* 00408598 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408599 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040859a PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040859d PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004085a0 CALL 0x406392 */
        c->r[4] -= 4; wr32(c->r[4], 0x4085a5u);
        recomp_call(c, 0x406392u);
        if (c->eip != 0x4085a5u) return;
    }
    c->eip = 0x4085a0u; recomp_jump(c, 0x4085a5u); return;
}
void fn_004085a5(X86 *RECOMP_CTX c) {
    {   /* 004085a5 ADD ESP,0x14 */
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
    c->r[3] = c->r[0];  /* 004085a8 MOV EBX,EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004085aa MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 004085ad CMP EAX,dword ptr [EBP + -0x18] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xffffffe8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4085b0u; recomp_jump(c, 0x408641u); return; }  /* 004085b0 JAE 0x408641 */
    c->eip = 0x4085b0u; recomp_jump(c, 0x4085b6u); return;
}
void fn_004085aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004085aa MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 004085ad CMP EAX,dword ptr [EBP + -0x18] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xffffffe8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4085b0u; recomp_jump(c, 0x408641u); return; }  /* 004085b0 JAE 0x408641 */
    c->eip = 0x4085b0u; recomp_jump(c, 0x4085b6u); return;
}
void fn_004085b6(X86 *RECOMP_CTX c) {
    {   /* 004085b6 CMP dword ptr [EBX],EDI */
        uint32_t ad_ = c->r[3];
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4085b8u; recomp_jump(c, 0x408636u); return; }  /* 004085b8 JG 0x408636 */
    c->eip = 0x4085b8u; recomp_jump(c, 0x4085bau); return;
}
void fn_004085ba(X86 *RECOMP_CTX c) {
    {   /* 004085ba CMP EDI,dword ptr [EBX + 0x4] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[3] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4085bdu; recomp_jump(c, 0x408636u); return; }  /* 004085bd JG 0x408636 */
    c->eip = 0x4085bdu; recomp_jump(c, 0x4085bfu); return;
}
void fn_004085bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x10u));  /* 004085bf MOV EAX,dword ptr [EBX + 0x10] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 004085c2 MOV dword ptr [EBP + 0x8],EAX */
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 004085c5 MOV EAX,dword ptr [EBX + 0xc] */
    {   /* 004085c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 004085ca MOV dword ptr [EBP + -0xc],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4085cdu; recomp_jump(c, 0x408633u); return; }  /* 004085cd JLE 0x408633 */
    c->eip = 0x4085cdu; recomp_jump(c, 0x4085cfu); return;
}
void fn_004085cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 004085cf MOV EAX,dword ptr [ESI + 0x1c] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004085d2 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[7] = (c->r[0] + 0x4u);  /* 004085d5 LEA EDI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32(c->r[0]);  /* 004085d8 MOV EAX,dword ptr [EAX] */
    {   /* 004085da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 004085dc MOV dword ptr [EBP + -0x8],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4085dfu; recomp_jump(c, 0x408600u); return; }  /* 004085df JLE 0x408600 */
    c->eip = 0x4085dfu; recomp_jump(c, 0x4085e1u); return;
}
void fn_004085e1(X86 *RECOMP_CTX c) {
    {   /* 004085e1 PUSH dword ptr [ESI + 0x1c] */
        uint32_t v_ = rd32((c->r[6] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004085e4 PUSH dword ptr [EDI] */
        uint32_t v_ = rd32(c->r[7]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004085e6 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004085e9 CALL 0x408729 */
        c->r[4] -= 4; wr32(c->r[4], 0x4085eeu);
        recomp_call(c, 0x408729u);
        if (c->eip != 0x4085eeu) return;
    }
    c->eip = 0x4085e9u; recomp_jump(c, 0x4085eeu); return;
}
void fn_004085ee(X86 *RECOMP_CTX c) {
    {   /* 004085ee ADD ESP,0xc */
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
    {   /* 004085f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4085f3u; recomp_jump(c, 0x40860fu); return; }  /* 004085f3 JNE 0x40860f */
    c->eip = 0x4085f3u; recomp_jump(c, 0x4085f5u); return;
}
void fn_004085f5(X86 *RECOMP_CTX c) {
    {   /* 004085f5 DEC dword ptr [EBP + -0x8] */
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
    {   /* 004085f8 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 004085fb CMP dword ptr [EBP + -0x8],EAX */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4085feu; recomp_jump(c, 0x4085e1u); return; }  /* 004085fe JG 0x4085e1 */
    c->eip = 0x4085feu; recomp_jump(c, 0x408600u); return;
}
void fn_00408600(X86 *RECOMP_CTX c) {
    {   /* 00408600 DEC dword ptr [EBP + -0xc] */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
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
    {   /* 00408603 ADD dword ptr [EBP + 0x8],0x10 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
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
    {   /* 00408607 CMP dword ptr [EBP + -0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40860bu; recomp_jump(c, 0x4085cfu); return; }  /* 0040860b JG 0x4085cf */
    c->eip = 0x40860bu; recomp_jump(c, 0x40860du); return;
}
void fn_0040860d(X86 *RECOMP_CTX c) {
    c->eip = 0x40860du; recomp_jump(c, 0x408633u); return;  /* 0040860d JMP 0x408633 */
}
void fn_0040860f(X86 *RECOMP_CTX c) {
    {   /* 0040860f PUSH dword ptr [EBP + -0x14] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffecu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408612 PUSH dword ptr [EBP + 0x24] */
        uint32_t v_ = rd32((c->r[5] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408615 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408618 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408619 PUSH dword ptr [EDI] */
        uint32_t v_ = rd32(c->r[7]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040861b PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040861e PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408621 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408624 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408627 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040862a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040862b CALL 0x40883a */
        c->r[4] -= 4; wr32(c->r[4], 0x408630u);
        recomp_call(c, 0x40883au);
        if (c->eip != 0x408630u) return;
    }
    c->eip = 0x40862bu; recomp_jump(c, 0x408630u); return;
}
void fn_00408630(X86 *RECOMP_CTX c) {
    {   /* 00408630 ADD ESP,0x2c */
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
    c->r[7] = rd32((c->r[5] + 0xfffffff0u));  /* 00408633 MOV EDI,dword ptr [EBP + -0x10] */
    {   /* 00408636 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 00408639 ADD EBX,0x14 */
        uint32_t a_ = c->r[3], b_ = 0x14u;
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
    c->eip = 0x40863cu; recomp_jump(c, 0x4085aau); return;  /* 0040863c JMP 0x4085aa */
}
void fn_00408633(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xfffffff0u));  /* 00408633 MOV EDI,dword ptr [EBP + -0x10] */
    {   /* 00408636 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 00408639 ADD EBX,0x14 */
        uint32_t a_ = c->r[3], b_ = 0x14u;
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
    c->eip = 0x40863cu; recomp_jump(c, 0x4085aau); return;  /* 0040863c JMP 0x4085aa */
}
void fn_00408636(X86 *RECOMP_CTX c) {
    {   /* 00408636 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 00408639 ADD EBX,0x14 */
        uint32_t a_ = c->r[3], b_ = 0x14u;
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
    c->eip = 0x40863cu; recomp_jump(c, 0x4085aau); return;  /* 0040863c JMP 0x4085aa */
}
void fn_00408641(X86 *RECOMP_CTX c) {
    {   /* 00408641 CMP byte ptr [EBP + 0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if (c->eflags_zf) { c->eip = 0x408645u; recomp_jump(c, 0x408651u); return; }  /* 00408645 JE 0x408651 */
    c->eip = 0x408645u; recomp_jump(c, 0x408647u); return;
}
void fn_00408647(X86 *RECOMP_CTX c) {
    {   /* 00408647 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408649 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040864a CALL 0x408baf */
        c->r[4] -= 4; wr32(c->r[4], 0x40864fu);
        recomp_call(c, 0x408bafu);
        if (c->eip != 0x40864fu) return;
    }
    c->eip = 0x40864au; recomp_jump(c, 0x40864fu); return;
}
void fn_0040864f(X86 *RECOMP_CTX c) {
    {   /* 0040864f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408650 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408651 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408652 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408653 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408654 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408655 RET */
}
void fn_00408651(X86 *RECOMP_CTX c) {
    {   /* 00408651 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408652 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408653 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408654 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408655 RET */
}
void fn_00408656(X86 *RECOMP_CTX c) {
    {   /* 00408656 CMP byte ptr [EBP + 0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if (!c->eflags_zf) { c->eip = 0x40865au; recomp_jump(c, 0x40867cu); return; }  /* 0040865a JNE 0x40867c */
    c->eip = 0x40865au; recomp_jump(c, 0x40865cu); return;
}
void fn_0040865c(X86 *RECOMP_CTX c) {
    {   /* 0040865c PUSH dword ptr [EBP + 0x24] */
        uint32_t v_ = rd32((c->r[5] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040865f PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408662 PUSH dword ptr [EBP + -0x10] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff0u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408665 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408668 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040866b PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040866e PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408671 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408672 CALL 0x408681 */
        c->r[4] -= 4; wr32(c->r[4], 0x408677u);
        recomp_call(c, 0x408681u);
        if (c->eip != 0x408677u) return;
    }
    c->eip = 0x408672u; recomp_jump(c, 0x408677u); return;
}
void fn_00408677(X86 *RECOMP_CTX c) {
    {   /* 00408677 ADD ESP,0x20 */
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
    c->eip = 0x40867au; recomp_jump(c, 0x408651u); return;  /* 0040867a JMP 0x408651 */
}
void fn_0040867c(X86 *RECOMP_CTX c) {
    c->eip = 0x40867cu; recomp_jump(c, 0x408c8cu); return;  /* 0040867c JMP 0x408c8c */
}
void fn_00408681(X86 *RECOMP_CTX c) {
    {   /* 00408681 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408682 MOV EBP,ESP */
    {   /* 00408684 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408685 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408686 CMP dword ptr [0x417290],0x0 */
        uint32_t ad_ = 0x417290u;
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
    {   /* 0040868d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040868e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x40868fu; recomp_jump(c, 0x4086b2u); return; }  /* 0040868f JE 0x4086b2 */
    c->eip = 0x40868fu; recomp_jump(c, 0x408691u); return;
}
void fn_00408691(X86 *RECOMP_CTX c) {
    {   /* 00408691 PUSH dword ptr [EBP + 0x24] */
        uint32_t v_ = rd32((c->r[5] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408694 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408697 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040869a PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040869d PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086a0 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086a3 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086a6 CALL 0x406269 */
        c->r[4] -= 4; wr32(c->r[4], 0x4086abu);
        recomp_call(c, 0x406269u);
        if (c->eip != 0x4086abu) return;
    }
    c->eip = 0x4086a6u; recomp_jump(c, 0x4086abu); return;
}
void fn_004086ab(X86 *RECOMP_CTX c) {
    {   /* 004086ab ADD ESP,0x1c */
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
    {   /* 004086ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4086b0u; recomp_jump(c, 0x408725u); return; }  /* 004086b0 JNE 0x408725 */
    c->eip = 0x4086b0u; recomp_jump(c, 0x4086b2u); return;
}
void fn_004086b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x1cu));  /* 004086b2 MOV EDI,dword ptr [EBP + 0x1c] */
    c->r[0] = (c->r[5] + 0xfffffff8u);  /* 004086b5 LEA EAX,dword ptr [EBP + -0x8] */
    {   /* 004086b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffffcu);  /* 004086b9 LEA EAX,dword ptr [EBP + -0x4] */
    {   /* 004086bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086be PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086c1 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086c4 CALL 0x406392 */
        c->r[4] -= 4; wr32(c->r[4], 0x4086c9u);
        recomp_call(c, 0x406392u);
        if (c->eip != 0x4086c9u) return;
    }
    c->eip = 0x4086c4u; recomp_jump(c, 0x4086c9u); return;
}
void fn_004086c9(X86 *RECOMP_CTX c) {
    {   /* 004086c9 ADD ESP,0x14 */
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
    c->r[6] = c->r[0];  /* 004086cc MOV ESI,EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004086ce MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 004086d1 CMP EAX,dword ptr [EBP + -0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xfffffff8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4086d4u; recomp_jump(c, 0x408725u); return; }  /* 004086d4 JAE 0x408725 */
    c->eip = 0x4086d4u; recomp_jump(c, 0x4086d6u); return;
}
void fn_004086ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004086ce MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 004086d1 CMP EAX,dword ptr [EBP + -0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xfffffff8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x4086d4u; recomp_jump(c, 0x408725u); return; }  /* 004086d4 JAE 0x408725 */
    c->eip = 0x4086d4u; recomp_jump(c, 0x4086d6u); return;
}
void fn_004086d6(X86 *RECOMP_CTX c) {
    {   /* 004086d6 CMP EDI,dword ptr [ESI] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[6]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4086d8u; recomp_jump(c, 0x40871du); return; }  /* 004086d8 JL 0x40871d */
    c->eip = 0x4086d8u; recomp_jump(c, 0x4086dau); return;
}
void fn_004086da(X86 *RECOMP_CTX c) {
    {   /* 004086da CMP EDI,dword ptr [ESI + 0x4] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[6] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4086ddu; recomp_jump(c, 0x40871du); return; }  /* 004086dd JG 0x40871d */
    c->eip = 0x4086ddu; recomp_jump(c, 0x4086dfu); return;
}
void fn_004086df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004086df MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 004086e2 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 004086e5 SHL EAX,0x4 */
    {   /* 004086e8 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32((c->r[0] + 0xfffffff4u));  /* 004086ea MOV ECX,dword ptr [EAX + -0xc] */
    {   /* 004086ed TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4086efu; recomp_jump(c, 0x4086f7u); return; }  /* 004086ef JE 0x4086f7 */
    c->eip = 0x4086efu; recomp_jump(c, 0x4086f1u); return;
}
void fn_004086f1(X86 *RECOMP_CTX c) {
    {   /* 004086f1 CMP byte ptr [ECX + 0x8],0x0 */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x4086f5u; recomp_jump(c, 0x40871du); return; }  /* 004086f5 JNE 0x40871d */
    c->eip = 0x4086f5u; recomp_jump(c, 0x4086f7u); return;
}
void fn_004086f7(X86 *RECOMP_CTX c) {
    {   /* 004086f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086f9 ADD EAX,-0x10 */
        uint32_t a_ = c->r[0], b_ = 0xfffffff0u;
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
    {   /* 004086fc PUSH dword ptr [EBP + 0x24] */
        uint32_t v_ = rd32((c->r[5] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004086ff PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408702 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408703 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408705 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408706 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408709 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040870c PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040870f PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408712 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408715 CALL 0x40883a */
        c->r[4] -= 4; wr32(c->r[4], 0x40871au);
        recomp_call(c, 0x40883au);
        if (c->eip != 0x40871au) return;
    }
    c->eip = 0x408715u; recomp_jump(c, 0x40871au); return;
}
void fn_0040871a(X86 *RECOMP_CTX c) {
    {   /* 0040871a ADD ESP,0x2c */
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
    {   /* 0040871d INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 00408720 ADD ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    c->eip = 0x408723u; recomp_jump(c, 0x4086ceu); return;  /* 00408723 JMP 0x4086ce */
}
void fn_0040871d(X86 *RECOMP_CTX c) {
    {   /* 0040871d INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 00408720 ADD ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    c->eip = 0x408723u; recomp_jump(c, 0x4086ceu); return;  /* 00408723 JMP 0x4086ce */
}
void fn_00408725(X86 *RECOMP_CTX c) {
    {   /* 00408725 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408726 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408727 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408728 RET */
}
void fn_00408729(X86 *RECOMP_CTX c) {
    {   /* 00408729 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040872a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0040872b MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0040872f MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00408732 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408734u; recomp_jump(c, 0x408780u); return; }  /* 00408734 JE 0x408780 */
    c->eip = 0x408734u; recomp_jump(c, 0x408736u); return;
}
void fn_00408736(X86 *RECOMP_CTX c) {
    {   /* 00408736 CMP byte ptr [EAX + 0x8],0x0 */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    c->r[2] = (c->r[0] + 0x8u);  /* 0040873a LEA EDX,dword ptr [EAX + 0x8] */
    if (c->eflags_zf) { c->eip = 0x40873du; recomp_jump(c, 0x408780u); return; }  /* 0040873d JE 0x408780 */
    c->eip = 0x40873du; recomp_jump(c, 0x40873fu); return;
}
void fn_0040873f(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0040873f MOV ESI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00408743 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 00408746 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x408748u; recomp_jump(c, 0x40875au); return; }  /* 00408748 JE 0x40875a */
    c->eip = 0x408748u; recomp_jump(c, 0x40874au); return;
}
void fn_0040874a(X86 *RECOMP_CTX c) {
    {   /* 0040874a ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 0040874d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040874e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040874f CALL 0x40c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x408754u);
        recomp_call(c, 0x40c850u);
        if (c->eip != 0x408754u) return;
    }
    c->eip = 0x40874fu; recomp_jump(c, 0x408754u); return;
}
void fn_00408754(X86 *RECOMP_CTX c) {
    {   /* 00408754 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408755 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408757 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x408758u; recomp_jump(c, 0x40877cu); return; }  /* 00408758 JNE 0x40877c */
    c->eip = 0x408758u; recomp_jump(c, 0x40875au); return;
}
void fn_0040875a(X86 *RECOMP_CTX c) {
    {   /* 0040875a TEST byte ptr [ESI],0x2 */
        uint32_t r_ = (rd8(c->r[6]) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40875du; recomp_jump(c, 0x408764u); return; }  /* 0040875d JE 0x408764 */
    c->eip = 0x40875du; recomp_jump(c, 0x40875fu); return;
}
void fn_0040875f(X86 *RECOMP_CTX c) {
    {   /* 0040875f TEST byte ptr [EDI],0x8 */
        uint32_t r_ = (rd8(c->r[7]) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408762u; recomp_jump(c, 0x40877cu); return; }  /* 00408762 JE 0x40877c */
    c->eip = 0x408762u; recomp_jump(c, 0x408764u); return;
}
void fn_00408764(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00408764 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[0]);  /* 00408768 MOV EAX,dword ptr [EAX] */
    {   /* 0040876a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40876cu; recomp_jump(c, 0x408773u); return; }  /* 0040876c JE 0x408773 */
    c->eip = 0x40876cu; recomp_jump(c, 0x40876eu); return;
}
void fn_0040876e(X86 *RECOMP_CTX c) {
    {   /* 0040876e TEST byte ptr [EDI],0x1 */
        uint32_t r_ = (rd8(c->r[7]) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408771u; recomp_jump(c, 0x40877cu); return; }  /* 00408771 JE 0x40877c */
    c->eip = 0x408771u; recomp_jump(c, 0x408773u); return;
}
void fn_00408773(X86 *RECOMP_CTX c) {
    {   /* 00408773 TEST AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408775u; recomp_jump(c, 0x408780u); return; }  /* 00408775 JE 0x408780 */
    c->eip = 0x408775u; recomp_jump(c, 0x408777u); return;
}
void fn_00408777(X86 *RECOMP_CTX c) {
    {   /* 00408777 TEST byte ptr [EDI],0x2 */
        uint32_t r_ = (rd8(c->r[7]) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40877au; recomp_jump(c, 0x408780u); return; }  /* 0040877a JNE 0x408780 */
    c->eip = 0x40877au; recomp_jump(c, 0x40877cu); return;
}
void fn_0040877c(X86 *RECOMP_CTX c) {
    {   /* 0040877c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40877eu; recomp_jump(c, 0x408783u); return;  /* 0040877e JMP 0x408783 */
}
void fn_00408780(X86 *RECOMP_CTX c) {
    {   /* 00408780 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408782 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 00408783 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408784 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408785 RET */
}
void fn_00408783(X86 *RECOMP_CTX c) {
    {   /* 00408783 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408784 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408785 RET */
}
void fn_00408786(X86 *RECOMP_CTX c) {
    {   /* 00408786 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408787 MOV EBP,ESP */
    {   /* 00408789 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040878b PUSH 0x4123e0 */
        uint32_t v_ = 0x4123e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408790 PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00408795 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0040879b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0040879c MOV dword ptr FS:[0x0],ESP */
    {   /* 004087a3 SUB ESP,0xc */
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
    {   /* 004087a6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004087a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004087a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 004087a9 MOV dword ptr [EBP + -0x18],ESP */
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 004087ac MOV EBX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[3] + 0x8u));  /* 004087af MOV ESI,dword ptr [EBX + 0x8] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 004087b2 MOV dword ptr [EBP + -0x1c],ESI */
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 004087b5 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 004087b8 CMP ESI,dword ptr [EBP + 0x14] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4087bbu; recomp_jump(c, 0x408812u); return; }  /* 004087bb JE 0x408812 */
    c->eip = 0x4087bbu; recomp_jump(c, 0x4087bdu); return;
}
void fn_004087b8(X86 *RECOMP_CTX c) {
    {   /* 004087b8 CMP ESI,dword ptr [EBP + 0x14] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4087bbu; recomp_jump(c, 0x408812u); return; }  /* 004087bb JE 0x408812 */
    c->eip = 0x4087bbu; recomp_jump(c, 0x4087bdu); return;
}
void fn_004087bd(X86 *RECOMP_CTX c) {
    {   /* 004087bd CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4087c0u; recomp_jump(c, 0x4087c7u); return; }  /* 004087c0 JLE 0x4087c7 */
    c->eip = 0x4087c0u; recomp_jump(c, 0x4087c2u); return;
}
void fn_004087c2(X86 *RECOMP_CTX c) {
    {   /* 004087c2 CMP ESI,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[7] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4087c5u; recomp_jump(c, 0x4087ccu); return; }  /* 004087c5 JL 0x4087cc */
    c->eip = 0x4087c5u; recomp_jump(c, 0x4087c7u); return;
}
void fn_004087c7(X86 *RECOMP_CTX c) {
    {   /* 004087c7 CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x4087ccu);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x4087ccu) return;
    }
    c->eip = 0x4087c7u; recomp_jump(c, 0x4087ccu); return;
}
void fn_004087cc(X86 *RECOMP_CTX c) {
    {   /* 004087cc AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 004087d0 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 8u + 0x4u));  /* 004087d3 MOV EAX,dword ptr [EAX + ESI*0x8 + 0x4] */
    {   /* 004087d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4087d9u; recomp_jump(c, 0x4087e7u); return; }  /* 004087d9 JE 0x4087e7 */
    c->eip = 0x4087d9u; recomp_jump(c, 0x4087dbu); return;
}
void fn_004087db(X86 *RECOMP_CTX c) {
    {   /* 004087db PUSH 0x103 */
        uint32_t v_ = 0x103u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004087e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004087e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004087e2 CALL 0x408c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4087e7u);
        recomp_call(c, 0x408c40u);
        if (c->eip != 0x4087e7u) return;
    }
    c->eip = 0x4087e2u; recomp_jump(c, 0x4087e7u); return;
}
void fn_004087e7(X86 *RECOMP_CTX c) {
    {   /* 004087e7 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4087ebu; recomp_jump(c, 0x408807u); return;  /* 004087eb JMP 0x408807 */
}
void fn_00408807(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00408807 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[6] * 8u));  /* 0040880a MOV ESI,dword ptr [EAX + ESI*0x8] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0040880d MOV dword ptr [EBP + -0x1c],ESI */
    c->eip = 0x408810u; recomp_jump(c, 0x4087b8u); return;  /* 00408810 JMP 0x4087b8 */
}
void fn_00408812(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[6]));  /* 00408812 MOV dword ptr [EBX + 0x8],ESI */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408815 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408818 MOV dword ptr FS:[0x0],ECX */
    {   /* 0040881f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408820 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408821 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408822 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408823 RET */
}
void fn_0040883a(X86 *RECOMP_CTX c) {
    {   /* 0040883a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040883b MOV EBP,ESP */
    {   /* 0040883d CMP dword ptr [EBP + 0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0x20u);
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
    {   /* 00408841 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x1cu));  /* 00408842 MOV EBX,dword ptr [EBP + 0x1c] */
    {   /* 00408845 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408846 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 00408847 MOV EDI,dword ptr [EBP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x40884au; recomp_jump(c, 0x40885cu); return; }  /* 0040884a JE 0x40885c */
    c->eip = 0x40884au; recomp_jump(c, 0x40884cu); return;
}
void fn_0040884c(X86 *RECOMP_CTX c) {
    {   /* 0040884c PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040884f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408850 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408851 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408854 CALL 0x4089eb */
        c->r[4] -= 4; wr32(c->r[4], 0x408859u);
        recomp_call(c, 0x4089ebu);
        if (c->eip != 0x408859u) return;
    }
    c->eip = 0x408854u; recomp_jump(c, 0x408859u); return;
}
void fn_00408859(X86 *RECOMP_CTX c) {
    {   /* 00408859 ADD ESP,0x10 */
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
    {   /* 0040885c CMP dword ptr [EBP + 0x2c],0x0 */
        uint32_t ad_ = (c->r[5] + 0x2cu);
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
    {   /* 00408860 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x408863u; recomp_jump(c, 0x408868u); return; }  /* 00408863 JNE 0x408868 */
    c->eip = 0x408863u; recomp_jump(c, 0x408865u); return;
}
void fn_0040885c(X86 *RECOMP_CTX c) {
    {   /* 0040885c CMP dword ptr [EBP + 0x2c],0x0 */
        uint32_t ad_ = (c->r[5] + 0x2cu);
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
    {   /* 00408860 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x408863u; recomp_jump(c, 0x408868u); return; }  /* 00408863 JNE 0x408868 */
    c->eip = 0x408863u; recomp_jump(c, 0x408865u); return;
}
void fn_00408865(X86 *RECOMP_CTX c) {
    {   /* 00408865 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x408866u; recomp_jump(c, 0x40886bu); return;  /* 00408866 JMP 0x40886b */
}
void fn_00408868(X86 *RECOMP_CTX c) {
    {   /* 00408868 PUSH dword ptr [EBP + 0x2c] */
        uint32_t v_ = rd32((c->r[5] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040886b CALL 0x40616b */
        c->r[4] -= 4; wr32(c->r[4], 0x408870u);
        recomp_call(c, 0x40616bu);
        if (c->eip != 0x408870u) return;
    }
    c->eip = 0x40886bu; recomp_jump(c, 0x408870u); return;
}
void fn_0040886b(X86 *RECOMP_CTX c) {
    {   /* 0040886b CALL 0x40616b */
        c->r[4] -= 4; wr32(c->r[4], 0x408870u);
        recomp_call(c, 0x40616bu);
        if (c->eip != 0x408870u) return;
    }
    c->eip = 0x40886bu; recomp_jump(c, 0x408870u); return;
}
void fn_00408870(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x24u));  /* 00408870 MOV ESI,dword ptr [EBP + 0x24] */
    {   /* 00408873 PUSH dword ptr [ESI] */
        uint32_t v_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408875 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408878 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040887b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040887c CALL 0x408786 */
        c->r[4] -= 4; wr32(c->r[4], 0x408881u);
        recomp_call(c, 0x408786u);
        if (c->eip != 0x408881u) return;
    }
    c->eip = 0x40887cu; recomp_jump(c, 0x408881u); return;
}
void fn_00408881(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00408881 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00408884 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408889 PUSH dword ptr [EBP + 0x28] */
        uint32_t v_ = rd32((c->r[5] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040888c INC EAX */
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
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 0040888d MOV dword ptr [EDI + 0x8],EAX */
    {   /* 00408890 PUSH dword ptr [EBX + 0xc] */
        uint32_t v_ = rd32((c->r[3] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408893 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408896 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408899 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040889a PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040889d CALL 0x4088b5 */
        c->r[4] -= 4; wr32(c->r[4], 0x4088a2u);
        recomp_call(c, 0x4088b5u);
        if (c->eip != 0x4088a2u) return;
    }
    c->eip = 0x40889du; recomp_jump(c, 0x4088a2u); return;
}
void fn_004088a2(X86 *RECOMP_CTX c) {
    {   /* 004088a2 ADD ESP,0x2c */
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
    {   /* 004088a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4088a7u; recomp_jump(c, 0x4088b0u); return; }  /* 004088a7 JE 0x4088b0 */
    c->eip = 0x4088a7u; recomp_jump(c, 0x4088a9u); return;
}
void fn_004088a9(X86 *RECOMP_CTX c) {
    {   /* 004088a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088ab CALL 0x406129 */
        c->r[4] -= 4; wr32(c->r[4], 0x4088b0u);
        recomp_call(c, 0x406129u);
        if (c->eip != 0x4088b0u) return;
    }
    c->eip = 0x4088abu; recomp_jump(c, 0x4088b0u); return;
}
void fn_004088b0(X86 *RECOMP_CTX c) {
    {   /* 004088b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004088b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004088b2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004088b3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004088b4 RET */
}
void fn_004088b5(X86 *RECOMP_CTX c) {
    {   /* 004088b5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004088b6 MOV EBP,ESP */
    {   /* 004088b8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088ba PUSH 0x4123f0 */
        uint32_t v_ = 0x4123f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088bf PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004088c4 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004088ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004088cb MOV dword ptr FS:[0x0],ESP */
    {   /* 004088d2 SUB ESP,0x1c */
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
    {   /* 004088d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004088d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 004088d8 MOV dword ptr [EBP + -0x18],ESP */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 004088db MOV EAX,dword ptr [EBP + 0x18] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 004088de MOV dword ptr [EBP + -0x2c],EAX */
    {   /* 004088e1 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[3]));  /* 004088e3 MOV dword ptr [EBP + -0x24],EBX */
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 004088e6 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0xfffffffcu));  /* 004088e9 MOV ECX,dword ptr [ESI + -0x4] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[1]));  /* 004088ec MOV dword ptr [EBP + -0x28],ECX */
    c->r[1] = rd32(0x417288u);  /* 004088ef MOV ECX,dword ptr [0x417288] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[1]));  /* 004088f5 MOV dword ptr [EBP + -0x1c],ECX */
    c->r[1] = rd32(0x41728cu);  /* 004088f8 MOV ECX,dword ptr [0x41728c] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[1]));  /* 004088fe MOV dword ptr [EBP + -0x20],ECX */
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 00408901 MOV EDI,dword ptr [EBP + 0x8] */
    wr32(0x417288u, (uint32_t)(c->r[7]));  /* 00408904 MOV dword ptr [0x417288],EDI */
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0040890a MOV ECX,dword ptr [EBP + 0x10] */
    wr32(0x41728cu, (uint32_t)(c->r[1]));  /* 0040890d MOV dword ptr [0x41728c],ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 00408913 MOV dword ptr [EBP + -0x4],EBX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 00408916 MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 0040891d PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408920 PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408923 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408924 PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408927 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408928 CALL 0x4061f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40892du);
        recomp_call(c, 0x4061f0u);
        if (c->eip != 0x40892du) return;
    }
    c->eip = 0x408928u; recomp_jump(c, 0x40892du); return;
}
void fn_0040892d(X86 *RECOMP_CTX c) {
    {   /* 0040892d ADD ESP,0x14 */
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
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 00408930 MOV dword ptr [EBP + -0x2c],EAX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 00408933 MOV dword ptr [EBP + -0x4],EBX */
    {   /* 00408936 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040893a CALL 0x40897b */
        c->r[4] -= 4; wr32(c->r[4], 0x40893fu);
        recomp_call(c, 0x40897bu);
        if (c->eip != 0x40893fu) return;
    }
    c->eip = 0x40893au; recomp_jump(c, 0x40893fu); return;
}
void fn_0040893f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffd4u));  /* 0040893f MOV EAX,dword ptr [EBP + -0x2c] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408942 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408945 MOV dword ptr FS:[0x0],ECX */
    {   /* 0040894c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040894d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040894e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040894f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408950 RET */
}
void fn_0040897b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 0040897b MOV EAX,dword ptr [EBP + -0x28] */
    wr32((c->r[6] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040897e MOV dword ptr [ESI + -0x4],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 00408981 MOV EAX,dword ptr [EBP + -0x1c] */
    wr32(0x417288u, (uint32_t)(c->r[0]));  /* 00408984 MOV dword ptr [0x417288],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 00408989 MOV EAX,dword ptr [EBP + -0x20] */
    wr32(0x41728cu, (uint32_t)(c->r[0]));  /* 0040898c MOV dword ptr [0x41728c],EAX */
    {   /* 00408991 CMP dword ptr [EDI],0xe06d7363 */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd32(ad_), b_ = 0xe06d7363u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408997u; recomp_jump(c, 0x4089c0u); return; }  /* 00408997 JNE 0x4089c0 */
    c->eip = 0x408997u; recomp_jump(c, 0x408999u); return;
}
void fn_00408999(X86 *RECOMP_CTX c) {
    {   /* 00408999 CMP dword ptr [EDI + 0x10],0x3 */
        uint32_t ad_ = (c->r[7] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40899du; recomp_jump(c, 0x4089c0u); return; }  /* 0040899d JNE 0x4089c0 */
    c->eip = 0x40899du; recomp_jump(c, 0x40899fu); return;
}
void fn_0040899f(X86 *RECOMP_CTX c) {
    {   /* 0040899f CMP dword ptr [EDI + 0x14],0x19930520 */
        uint32_t ad_ = (c->r[7] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x19930520u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4089a6u; recomp_jump(c, 0x4089c0u); return; }  /* 004089a6 JNE 0x4089c0 */
    c->eip = 0x4089a6u; recomp_jump(c, 0x4089a8u); return;
}
void fn_004089a8(X86 *RECOMP_CTX c) {
    {   /* 004089a8 CMP dword ptr [EBP + -0x24],EBX */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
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
    if (!c->eflags_zf) { c->eip = 0x4089abu; recomp_jump(c, 0x4089c0u); return; }  /* 004089ab JNE 0x4089c0 */
    c->eip = 0x4089abu; recomp_jump(c, 0x4089adu); return;
}
void fn_004089ad(X86 *RECOMP_CTX c) {
    {   /* 004089ad CMP dword ptr [EBP + -0x2c],EBX */
        uint32_t ad_ = (c->r[5] + 0xffffffd4u);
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
    if (c->eflags_zf) { c->eip = 0x4089b0u; recomp_jump(c, 0x4089c0u); return; }  /* 004089b0 JE 0x4089c0 */
    c->eip = 0x4089b0u; recomp_jump(c, 0x4089b2u); return;
}
void fn_004089b2(X86 *RECOMP_CTX c) {
    {   /* 004089b2 CALL 0x4064ba */
        c->r[4] -= 4; wr32(c->r[4], 0x4089b7u);
        recomp_call(c, 0x4064bau);
        if (c->eip != 0x4089b7u) return;
    }
    c->eip = 0x4089b2u; recomp_jump(c, 0x4089b7u); return;
}
void fn_004089b7(X86 *RECOMP_CTX c) {
    {   /* 004089b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004089b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004089b9 CALL 0x408baf */
        c->r[4] -= 4; wr32(c->r[4], 0x4089beu);
        recomp_call(c, 0x408bafu);
        if (c->eip != 0x4089beu) return;
    }
    c->eip = 0x4089b9u; recomp_jump(c, 0x4089beu); return;
}
void fn_004089be(X86 *RECOMP_CTX c) {
    {   /* 004089be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 004089bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004089c0 RET */
}
void fn_004089c0(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004089c0 RET */
}
void fn_004089eb(X86 *RECOMP_CTX c) {
    {   /* 004089eb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004089ec MOV EBP,ESP */
    {   /* 004089ee PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004089f0 PUSH 0x412408 */
        uint32_t v_ = 0x412408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004089f5 PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004089fa MOV EAX,dword ptr FS:[0x0] */
    {   /* 00408a00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00408a01 MOV dword ptr FS:[0x0],ESP */
    {   /* 00408a08 SUB ESP,0xc */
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
    {   /* 00408a0b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a0c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a0d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 00408a0e MOV dword ptr [EBP + -0x18],ESP */
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 00408a11 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00408a14 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00408a17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a19u; recomp_jump(c, 0x408b94u); return; }  /* 00408a19 JE 0x408b94 */
    c->eip = 0x408a19u; recomp_jump(c, 0x408a1fu); return;
}
void fn_00408a1f(X86 *RECOMP_CTX c) {
    {   /* 00408a1f CMP byte ptr [EAX + 0x8],0x0 */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x408a23u; recomp_jump(c, 0x408b94u); return; }  /* 00408a23 JE 0x408b94 */
    c->eip = 0x408a23u; recomp_jump(c, 0x408a29u); return;
}
void fn_00408a29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 00408a29 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 00408a2c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a2eu; recomp_jump(c, 0x408b94u); return; }  /* 00408a2e JE 0x408b94 */
    c->eip = 0x408a2eu; recomp_jump(c, 0x408a34u); return;
}
void fn_00408a34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 00408a34 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[7] = (c->r[0] + c->r[2] + 0xcu);  /* 00408a37 LEA EDI,dword ptr [EAX + EDX*0x1 + 0xc] */
    {   /* 00408a3b AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408a3f TEST byte ptr [ECX],0x8 */
        uint32_t r_ = (rd8(c->r[1]) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a42u; recomp_jump(c, 0x408a88u); return; }  /* 00408a42 JE 0x408a88 */
    c->eip = 0x408a42u; recomp_jump(c, 0x408a44u); return;
}
void fn_00408a44(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 00408a44 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 00408a47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a49 PUSH dword ptr [ESI + 0x18] */
        uint32_t v_ = rd32((c->r[6] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a4c CALL 0x40d395 */
        c->r[4] -= 4; wr32(c->r[4], 0x408a51u);
        recomp_call(c, 0x40d395u);
        if (c->eip != 0x408a51u) return;
    }
    c->eip = 0x408a4cu; recomp_jump(c, 0x408a51u); return;
}
void fn_00408a51(X86 *RECOMP_CTX c) {
    {   /* 00408a51 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a52 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a55u; recomp_jump(c, 0x408b8bu); return; }  /* 00408a55 JE 0x408b8b */
    c->eip = 0x408a55u; recomp_jump(c, 0x408a5bu); return;
}
void fn_00408a5b(X86 *RECOMP_CTX c) {
    {   /* 00408a5b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a5e CALL 0x40d3b1 */
        c->r[4] -= 4; wr32(c->r[4], 0x408a63u);
        recomp_call(c, 0x40d3b1u);
        if (c->eip != 0x408a63u) return;
    }
    c->eip = 0x408a5eu; recomp_jump(c, 0x408a63u); return;
}
void fn_00408a63(X86 *RECOMP_CTX c) {
    {   /* 00408a63 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a64 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a67u; recomp_jump(c, 0x408b8bu); return; }  /* 00408a67 JE 0x408b8b */
    c->eip = 0x408a67u; recomp_jump(c, 0x408a6du); return;
}
void fn_00408a6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 00408a6d MOV EAX,dword ptr [ESI + 0x18] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00408a70 MOV dword ptr [EDI],EAX */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 00408a72 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 00408a75 ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 00408a78 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a7a CALL 0x408c16 */
        c->r[4] -= 4; wr32(c->r[4], 0x408a7fu);
        recomp_call(c, 0x408c16u);
        if (c->eip != 0x408a7fu) return;
    }
    c->eip = 0x408a7au; recomp_jump(c, 0x408a7fu); return;
}
void fn_00408a79(X86 *RECOMP_CTX c) {
    {   /* 00408a79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a7a CALL 0x408c16 */
        c->r[4] -= 4; wr32(c->r[4], 0x408a7fu);
        recomp_call(c, 0x408c16u);
        if (c->eip != 0x408a7fu) return;
    }
    c->eip = 0x408a7au; recomp_jump(c, 0x408a7fu); return;
}
void fn_00408a7f(X86 *RECOMP_CTX c) {
    {   /* 00408a7f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a80 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00408a81 MOV dword ptr [EDI],EAX */
    c->eip = 0x408a83u; recomp_jump(c, 0x408b90u); return;  /* 00408a83 JMP 0x408b90 */
}
void fn_00408a88(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 00408a88 MOV ESI,dword ptr [EBP + 0x14] */
    {   /* 00408a8b TEST byte ptr [ESI],0x1 */
        uint32_t r_ = (rd8(c->r[6]) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408a8eu; recomp_jump(c, 0x408ae2u); return; }  /* 00408a8e JE 0x408ae2 */
    c->eip = 0x408a8eu; recomp_jump(c, 0x408a90u); return;
}
void fn_00408a90(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 00408a90 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 00408a93 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a95 PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408a98 CALL 0x40d395 */
        c->r[4] -= 4; wr32(c->r[4], 0x408a9du);
        recomp_call(c, 0x40d395u);
        if (c->eip != 0x408a9du) return;
    }
    c->eip = 0x408a98u; recomp_jump(c, 0x408a9du); return;
}
void fn_00408a9d(X86 *RECOMP_CTX c) {
    {   /* 00408a9d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408a9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408aa1u; recomp_jump(c, 0x408b8bu); return; }  /* 00408aa1 JE 0x408b8b */
    c->eip = 0x408aa1u; recomp_jump(c, 0x408aa7u); return;
}
void fn_00408aa7(X86 *RECOMP_CTX c) {
    {   /* 00408aa7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408aa9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408aaa CALL 0x40d3b1 */
        c->r[4] -= 4; wr32(c->r[4], 0x408aafu);
        recomp_call(c, 0x40d3b1u);
        if (c->eip != 0x408aafu) return;
    }
    c->eip = 0x408aaau; recomp_jump(c, 0x408aafu); return;
}
void fn_00408aaf(X86 *RECOMP_CTX c) {
    {   /* 00408aaf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408ab0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408ab1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408ab3u; recomp_jump(c, 0x408b8bu); return; }  /* 00408ab3 JE 0x408b8b */
    c->eip = 0x408ab3u; recomp_jump(c, 0x408ab9u); return;
}
void fn_00408ab9(X86 *RECOMP_CTX c) {
    {   /* 00408ab9 PUSH dword ptr [ESI + 0x14] */
        uint32_t v_ = rd32((c->r[6] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408abc PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408abf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408ac0 CALL 0x4068c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408ac5u);
        recomp_call(c, 0x4068c0u);
        if (c->eip != 0x408ac5u) return;
    }
    c->eip = 0x408ac0u; recomp_jump(c, 0x408ac5u); return;
}
void fn_00408ac5(X86 *RECOMP_CTX c) {
    {   /* 00408ac5 ADD ESP,0xc */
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
    {   /* 00408ac8 CMP dword ptr [ESI + 0x14],0x4 */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x408accu; recomp_jump(c, 0x408b90u); return; }  /* 00408acc JNE 0x408b90 */
    c->eip = 0x408accu; recomp_jump(c, 0x408ad2u); return;
}
void fn_00408ad2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00408ad2 MOV EAX,dword ptr [EDI] */
    {   /* 00408ad4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408ad6u; recomp_jump(c, 0x408b90u); return; }  /* 00408ad6 JE 0x408b90 */
    c->eip = 0x408ad6u; recomp_jump(c, 0x408adcu); return;
}
void fn_00408adc(X86 *RECOMP_CTX c) {
    {   /* 00408adc ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 00408adf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x408ae0u; recomp_jump(c, 0x408a79u); return;  /* 00408ae0 JMP 0x408a79 */
}
void fn_00408ae2(X86 *RECOMP_CTX c) {
    {   /* 00408ae2 CMP dword ptr [ESI + 0x18],0x0 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 00408ae6 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 00408ae9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408aeb PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x408aeeu; recomp_jump(c, 0x408b2au); return; }  /* 00408aee JNE 0x408b2a */
    c->eip = 0x408aeeu; recomp_jump(c, 0x408af0u); return;
}
void fn_00408af0(X86 *RECOMP_CTX c) {
    {   /* 00408af0 CALL 0x40d395 */
        c->r[4] -= 4; wr32(c->r[4], 0x408af5u);
        recomp_call(c, 0x40d395u);
        if (c->eip != 0x408af5u) return;
    }
    c->eip = 0x408af0u; recomp_jump(c, 0x408af5u); return;
}
void fn_00408af5(X86 *RECOMP_CTX c) {
    {   /* 00408af5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408af6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408af7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408af9u; recomp_jump(c, 0x408b8bu); return; }  /* 00408af9 JE 0x408b8b */
    c->eip = 0x408af9u; recomp_jump(c, 0x408affu); return;
}
void fn_00408aff(X86 *RECOMP_CTX c) {
    {   /* 00408aff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b02 CALL 0x40d3b1 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b07u);
        recomp_call(c, 0x40d3b1u);
        if (c->eip != 0x408b07u) return;
    }
    c->eip = 0x408b02u; recomp_jump(c, 0x408b07u); return;
}
void fn_00408b07(X86 *RECOMP_CTX c) {
    {   /* 00408b07 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b08 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408b0bu; recomp_jump(c, 0x408b8bu); return; }  /* 00408b0b JE 0x408b8b */
    c->eip = 0x408b0bu; recomp_jump(c, 0x408b0du); return;
}
void fn_00408b0d(X86 *RECOMP_CTX c) {
    {   /* 00408b0d PUSH dword ptr [ESI + 0x14] */
        uint32_t v_ = rd32((c->r[6] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b10 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 00408b13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b14 PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b17 CALL 0x408c16 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b1cu);
        recomp_call(c, 0x408c16u);
        if (c->eip != 0x408b1cu) return;
    }
    c->eip = 0x408b17u; recomp_jump(c, 0x408b1cu); return;
}
void fn_00408b1c(X86 *RECOMP_CTX c) {
    {   /* 00408b1c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b1d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b1f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b20 CALL 0x4068c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b25u);
        recomp_call(c, 0x4068c0u);
        if (c->eip != 0x408b25u) return;
    }
    c->eip = 0x408b20u; recomp_jump(c, 0x408b25u); return;
}
void fn_00408b25(X86 *RECOMP_CTX c) {
    {   /* 00408b25 ADD ESP,0xc */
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
    c->eip = 0x408b28u; recomp_jump(c, 0x408b90u); return;  /* 00408b28 JMP 0x408b90 */
}
void fn_00408b2a(X86 *RECOMP_CTX c) {
    {   /* 00408b2a CALL 0x40d395 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b2fu);
        recomp_call(c, 0x40d395u);
        if (c->eip != 0x408b2fu) return;
    }
    c->eip = 0x408b2au; recomp_jump(c, 0x408b2fu); return;
}
void fn_00408b2f(X86 *RECOMP_CTX c) {
    {   /* 00408b2f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b30 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408b33u; recomp_jump(c, 0x408b8bu); return; }  /* 00408b33 JE 0x408b8b */
    c->eip = 0x408b33u; recomp_jump(c, 0x408b35u); return;
}
void fn_00408b35(X86 *RECOMP_CTX c) {
    {   /* 00408b35 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b37 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b38 CALL 0x40d3b1 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b3du);
        recomp_call(c, 0x40d3b1u);
        if (c->eip != 0x408b3du) return;
    }
    c->eip = 0x408b38u; recomp_jump(c, 0x408b3du); return;
}
void fn_00408b3d(X86 *RECOMP_CTX c) {
    {   /* 00408b3d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408b41u; recomp_jump(c, 0x408b8bu); return; }  /* 00408b41 JE 0x408b8b */
    c->eip = 0x408b41u; recomp_jump(c, 0x408b43u); return;
}
void fn_00408b43(X86 *RECOMP_CTX c) {
    {   /* 00408b43 PUSH dword ptr [ESI + 0x18] */
        uint32_t v_ = rd32((c->r[6] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b46 CALL 0x40d3cd */
        c->r[4] -= 4; wr32(c->r[4], 0x408b4bu);
        recomp_call(c, 0x40d3cdu);
        if (c->eip != 0x408b4bu) return;
    }
    c->eip = 0x408b46u; recomp_jump(c, 0x408b4bu); return;
}
void fn_00408b4b(X86 *RECOMP_CTX c) {
    {   /* 00408b4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408b4eu; recomp_jump(c, 0x408b8bu); return; }  /* 00408b4e JE 0x408b8b */
    c->eip = 0x408b4eu; recomp_jump(c, 0x408b50u); return;
}
void fn_00408b50(X86 *RECOMP_CTX c) {
    {   /* 00408b50 TEST byte ptr [ESI],0x4 */
        uint32_t r_ = (rd8(c->r[6]) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408b53u; recomp_jump(c, 0x408b71u); return; }  /* 00408b53 JE 0x408b71 */
    c->eip = 0x408b53u; recomp_jump(c, 0x408b55u); return;
}
void fn_00408b55(X86 *RECOMP_CTX c) {
    {   /* 00408b55 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 00408b57 LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 00408b5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b5b PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b5e CALL 0x408c16 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b63u);
        recomp_call(c, 0x408c16u);
        if (c->eip != 0x408b63u) return;
    }
    c->eip = 0x408b5eu; recomp_jump(c, 0x408b63u); return;
}
void fn_00408b63(X86 *RECOMP_CTX c) {
    {   /* 00408b63 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b64 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b66 PUSH dword ptr [ESI + 0x18] */
        uint32_t v_ = rd32((c->r[6] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b6a CALL 0x406164 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b6fu);
        recomp_call(c, 0x406164u);
        if (c->eip != 0x408b6fu) return;
    }
    c->eip = 0x408b6au; recomp_jump(c, 0x408b6fu); return;
}
void fn_00408b6f(X86 *RECOMP_CTX c) {
    c->eip = 0x408b6fu; recomp_jump(c, 0x408b90u); return;  /* 00408b6f JMP 0x408b90 */
}
void fn_00408b71(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 00408b71 LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 00408b74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b75 PUSH dword ptr [EBX + 0x18] */
        uint32_t v_ = rd32((c->r[3] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b78 CALL 0x408c16 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b7du);
        recomp_call(c, 0x408c16u);
        if (c->eip != 0x408b7du) return;
    }
    c->eip = 0x408b78u; recomp_jump(c, 0x408b7du); return;
}
void fn_00408b7d(X86 *RECOMP_CTX c) {
    {   /* 00408b7d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408b7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b80 PUSH dword ptr [ESI + 0x18] */
        uint32_t v_ = rd32((c->r[6] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408b84 CALL 0x40615d */
        c->r[4] -= 4; wr32(c->r[4], 0x408b89u);
        recomp_call(c, 0x40615du);
        if (c->eip != 0x408b89u) return;
    }
    c->eip = 0x408b84u; recomp_jump(c, 0x408b89u); return;
}
void fn_00408b89(X86 *RECOMP_CTX c) {
    c->eip = 0x408b89u; recomp_jump(c, 0x408b90u); return;  /* 00408b89 JMP 0x408b90 */
}
void fn_00408b8b(X86 *RECOMP_CTX c) {
    {   /* 00408b8b CALL 0x408ce2 */
        c->r[4] -= 4; wr32(c->r[4], 0x408b90u);
        recomp_call(c, 0x408ce2u);
        if (c->eip != 0x408b90u) return;
    }
    c->eip = 0x408b8bu; recomp_jump(c, 0x408b90u); return;
}
void fn_00408b90(X86 *RECOMP_CTX c) {
    {   /* 00408b90 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408b94 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408b97 MOV dword ptr FS:[0x0],ECX */
    {   /* 00408b9e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408b9f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408ba0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408ba1 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408ba2 RET */
}
void fn_00408b94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408b94 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408b97 MOV dword ptr FS:[0x0],ECX */
    {   /* 00408b9e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408b9f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408ba0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408ba1 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408ba2 RET */
}
void fn_00408baf(X86 *RECOMP_CTX c) {
    {   /* 00408baf PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408bb0 MOV EBP,ESP */
    {   /* 00408bb2 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bb4 PUSH 0x412418 */
        uint32_t v_ = 0x412418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bb9 PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00408bbe MOV EAX,dword ptr FS:[0x0] */
    {   /* 00408bc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00408bc5 MOV dword ptr FS:[0x0],ESP */
    {   /* 00408bcc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bcd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bcf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bd0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 00408bd1 MOV dword ptr [EBP + -0x18],ESP */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00408bd4 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00408bd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408bd9u; recomp_jump(c, 0x408bf6u); return; }  /* 00408bd9 JE 0x408bf6 */
    c->eip = 0x408bd9u; recomp_jump(c, 0x408bdbu); return;
}
void fn_00408bdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 00408bdb MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 00408bde MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 00408be1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408be3u; recomp_jump(c, 0x408bf6u); return; }  /* 00408be3 JE 0x408bf6 */
    c->eip = 0x408be3u; recomp_jump(c, 0x408be5u); return;
}
void fn_00408be5(X86 *RECOMP_CTX c) {
    {   /* 00408be5 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408be9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bea PUSH dword ptr [EAX + 0x18] */
        uint32_t v_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408bed CALL 0x40615d */
        c->r[4] -= 4; wr32(c->r[4], 0x408bf2u);
        recomp_call(c, 0x40615du);
        if (c->eip != 0x408bf2u) return;
    }
    c->eip = 0x408bedu; recomp_jump(c, 0x408bf2u); return;
}
void fn_00408bf2(X86 *RECOMP_CTX c) {
    {   /* 00408bf2 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408bf6 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408bf9 MOV dword ptr FS:[0x0],ECX */
    {   /* 00408c00 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408c01 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408c02 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408c03 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408c04 RET */
}
void fn_00408bf6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 00408bf6 MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00408bf9 MOV dword ptr FS:[0x0],ECX */
    {   /* 00408c00 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408c01 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00408c02 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408c03 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408c04 RET */
}
void fn_00408c16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00408c16 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00408c1a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00408c1b MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 00408c1f MOV EAX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 00408c21 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 00408c24 ADD EAX,ESI */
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
    {   /* 00408c26 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x408c28u; recomp_jump(c, 0x408c37u); return; }  /* 00408c28 JL 0x408c37 */
    c->eip = 0x408c28u; recomp_jump(c, 0x408c2au); return;
}
void fn_00408c2a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[2] + c->r[6]));  /* 00408c2a MOV ESI,dword ptr [EDX + ESI*0x1] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00408c2d MOV ECX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[6] + c->r[1]));  /* 00408c30 MOV ECX,dword ptr [ESI + ECX*0x1] */
    {   /* 00408c33 ADD ECX,EDX */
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
    {   /* 00408c35 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    {   /* 00408c37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408c38 RET */
}
void fn_00408c37(X86 *RECOMP_CTX c) {
    {   /* 00408c37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00408c38 RET */
}
void fn_00408c40(X86 *RECOMP_CTX c) {
    {   /* 00408c40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408c41 MOV EBP,ESP */
    {   /* 00408c43 SUB ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    {   /* 00408c46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c47 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 00408c48 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 00408c4b ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 00408c4e MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00408c51 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 00408c54 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c55 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 00408c58 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[5] = rd32((c->r[5] + 0xfffffffcu));  /* 00408c5b MOV EBP,dword ptr [EBP + -0x4] */
    {   /* 00408c5e CALL 0x4064dd */
        c->r[4] -= 4; wr32(c->r[4], 0x408c63u);
        recomp_call(c, 0x4064ddu);
        if (c->eip != 0x408c63u) return;
    }
    c->eip = 0x408c5eu; recomp_jump(c, 0x408c63u); return;
}
void fn_00408c63(X86 *RECOMP_CTX c) {
    {   /* 00408c63 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c65 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x408c67u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x408c67u) return;
    }
    c->eip = 0x408c65u; recomp_jump(c, 0x408c67u); return;
}
void fn_00408c67(X86 *RECOMP_CTX c) {
    {   /* 00408c67 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00408c68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = c->r[5];  /* 00408c69 MOV EBX,EBP */
    {   /* 00408c6b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 00408c6c MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 00408c6f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[3];  /* 00408c70 MOV EBP,EBX */
    {   /* 00408c72 CMP ECX,0x100 */
        uint32_t a_ = c->r[1], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x408c78u; recomp_jump(c, 0x408c7fu); return; }  /* 00408c78 JNE 0x408c7f */
    c->eip = 0x408c78u; recomp_jump(c, 0x408c7au); return;
}
void fn_00408c7a(X86 *RECOMP_CTX c) {
    c->r[1] = 0x2u;  /* 00408c7a MOV ECX,0x2 */
    {   /* 00408c7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c80 CALL 0x4064dd */
        c->r[4] -= 4; wr32(c->r[4], 0x408c85u);
        recomp_call(c, 0x4064ddu);
        if (c->eip != 0x408c85u) return;
    }
    c->eip = 0x408c80u; recomp_jump(c, 0x408c85u); return;
}
void fn_00408c7f(X86 *RECOMP_CTX c) {
    {   /* 00408c7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c80 CALL 0x4064dd */
        c->r[4] -= 4; wr32(c->r[4], 0x408c85u);
        recomp_call(c, 0x4064ddu);
        if (c->eip != 0x408c85u) return;
    }
    c->eip = 0x408c80u; recomp_jump(c, 0x408c85u); return;
}
void fn_00408c85(X86 *RECOMP_CTX c) {
    {   /* 00408c85 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00408c86 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00408c87 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 00408c88 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00408c89 RET 0xc */
}
void fn_00408c8c(X86 *RECOMP_CTX c) {
    {   /* 00408c8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408c8d MOV EBP,ESP */
    {   /* 00408c8f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c91 PUSH 0x412428 */
        uint32_t v_ = 0x412428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408c96 PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00408c9b MOV EAX,dword ptr FS:[0x0] */
    {   /* 00408ca1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00408ca2 MOV dword ptr FS:[0x0],ESP */
    {   /* 00408ca9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408caa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408cab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408cac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408cad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 00408cae MOV dword ptr [EBP + -0x18],ESP */
    {   /* 00408cb1 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0x417294u);  /* 00408cb5 MOV EAX,dword ptr [0x417294] */
    {   /* 00408cba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408cbcu; recomp_jump(c, 0x408cd4u); return; }  /* 00408cbc JE 0x408cd4 */
    c->eip = 0x408cbcu; recomp_jump(c, 0x408cbeu); return;
}
void fn_00408cbe(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 00408cbe MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 00408cc5 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x408cc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x408cc7u) return;
    }
    c->eip = 0x408cc5u; recomp_jump(c, 0x408cc7u); return;
}
void fn_00408cc7(X86 *RECOMP_CTX c) {
    c->eip = 0x408cc7u; recomp_jump(c, 0x408cd0u); return;  /* 00408cc7 JMP 0x408cd0 */
}
void fn_00408cd0(X86 *RECOMP_CTX c) {
    {   /* 00408cd0 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408cd4 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408cd8 CALL 0x408cdd */
        c->r[4] -= 4; wr32(c->r[4], 0x408cddu);
        recomp_call(c, 0x408cddu);
        if (c->eip != 0x408cddu) return;
    }
    c->eip = 0x408cd8u; recomp_jump(c, 0x408cddu); return;
}
void fn_00408cd4(X86 *RECOMP_CTX c) {
    {   /* 00408cd4 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408cd8 CALL 0x408cdd */
        c->r[4] -= 4; wr32(c->r[4], 0x408cddu);
        recomp_call(c, 0x408cddu);
        if (c->eip != 0x408cddu) return;
    }
    c->eip = 0x408cd8u; recomp_jump(c, 0x408cddu); return;
}
void fn_00408cdd(X86 *RECOMP_CTX c) {
    c->eip = 0x408cddu; recomp_jump(c, 0x40d3e5u); return;  /* 00408cdd JMP 0x40d3e5 */
}
void fn_00408ce2(X86 *RECOMP_CTX c) {
    {   /* 00408ce2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00408ce3 MOV EBP,ESP */
    {   /* 00408ce5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408ce7 PUSH 0x412440 */
        uint32_t v_ = 0x412440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408cec PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00408cf1 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00408cf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00408cf8 MOV dword ptr FS:[0x0],ESP */
    {   /* 00408cff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408d00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408d01 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408d02 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00408d03 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 00408d04 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 00408d07 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0x4146d4u);  /* 00408d0b MOV EAX,dword ptr [0x4146d4] */
    {   /* 00408d10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x408d12u; recomp_jump(c, 0x408d2au); return; }  /* 00408d12 JE 0x408d2a */
    c->eip = 0x408d12u; recomp_jump(c, 0x408d14u); return;
}
void fn_00408d14(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 00408d14 MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 00408d1b CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x408d1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x408d1du) return;
    }
    c->eip = 0x408d1bu; recomp_jump(c, 0x408d1du); return;
}
void fn_00408d1d(X86 *RECOMP_CTX c) {
    c->eip = 0x408d1du; recomp_jump(c, 0x408d26u); return;  /* 00408d1d JMP 0x408d26 */
}
void fn_00408d26(X86 *RECOMP_CTX c) {
    {   /* 00408d26 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408d2a OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408d2e CALL 0x408d33 */
        c->r[4] -= 4; wr32(c->r[4], 0x408d33u);
        recomp_call(c, 0x408d33u);
        if (c->eip != 0x408d33u) return;
    }
    c->eip = 0x408d2eu; recomp_jump(c, 0x408d33u); return;
}
void fn_00408d2a(X86 *RECOMP_CTX c) {
    {   /* 00408d2a OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00408d2e CALL 0x408d33 */
        c->r[4] -= 4; wr32(c->r[4], 0x408d33u);
        recomp_call(c, 0x408d33u);
        if (c->eip != 0x408d33u) return;
    }
    c->eip = 0x408d2eu; recomp_jump(c, 0x408d33u); return;
}
void fn_00408d33(X86 *RECOMP_CTX c) {
    c->eip = 0x408d33u; recomp_jump(c, 0x408c8cu); return;  /* 00408d33 JMP 0x408c8c */
}
void fn_0040bd51(X86 *RECOMP_CTX c) {
    {   /* 0040bd51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0040bd52 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0040bd56 PUSH dword ptr [ESI + 0x10] */
        uint32_t v_ = rd32((c->r[6] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bd59 CALL 0x40da72 */
        c->r[4] -= 4; wr32(c->r[4], 0x40bd5eu);
        recomp_call(c, 0x40da72u);
        if (c->eip != 0x40bd5eu) return;
    }
    c->eip = 0x40bd59u; recomp_jump(c, 0x40bd5eu); return;
}
void fn_0040bd5e(X86 *RECOMP_CTX c) {
    {   /* 0040bd5e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bd60 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40bd61u; recomp_jump(c, 0x40bddau); return; }  /* 0040bd61 JE 0x40bdda */
    c->eip = 0x40bd61u; recomp_jump(c, 0x40bd63u); return;
}
void fn_0040bd63(X86 *RECOMP_CTX c) {
    {   /* 0040bd63 CMP ESI,0x414450 */
        uint32_t a_ = c->r[6], b_ = 0x414450u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40bd69u; recomp_jump(c, 0x40bd6fu); return; }  /* 0040bd69 JNE 0x40bd6f */
    c->eip = 0x40bd69u; recomp_jump(c, 0x40bd6bu); return;
}
void fn_0040bd6b(X86 *RECOMP_CTX c) {
    {   /* 0040bd6b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40bd6du; recomp_jump(c, 0x40bd7au); return;  /* 0040bd6d JMP 0x40bd7a */
}
void fn_0040bd6f(X86 *RECOMP_CTX c) {
    {   /* 0040bd6f CMP ESI,0x414470 */
        uint32_t a_ = c->r[6], b_ = 0x414470u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40bd75u; recomp_jump(c, 0x40bddau); return; }  /* 0040bd75 JNE 0x40bdda */
    c->eip = 0x40bd75u; recomp_jump(c, 0x40bd77u); return;
}
void fn_0040bd77(X86 *RECOMP_CTX c) {
    {   /* 0040bd77 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bd79 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040bd7a INC dword ptr [0x417274] */
        uint32_t ad_ = 0x417274u;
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
    {   /* 0040bd80 TEST word ptr [ESI + 0xc],0x10c */
        uint32_t r_ = (rd16((c->r[6] + 0xcu)) & 0x10cu) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40bd86u; recomp_jump(c, 0x40bddau); return; }  /* 0040bd86 JNE 0x40bdda */
    c->eip = 0x40bd86u; recomp_jump(c, 0x40bd88u); return;
}
void fn_0040bd7a(X86 *RECOMP_CTX c) {
    {   /* 0040bd7a INC dword ptr [0x417274] */
        uint32_t ad_ = 0x417274u;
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
    {   /* 0040bd80 TEST word ptr [ESI + 0xc],0x10c */
        uint32_t r_ = (rd16((c->r[6] + 0xcu)) & 0x10cu) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40bd86u; recomp_jump(c, 0x40bddau); return; }  /* 0040bd86 JNE 0x40bdda */
    c->eip = 0x40bd86u; recomp_jump(c, 0x40bd88u); return;
}
void fn_0040bd88(X86 *RECOMP_CTX c) {
    {   /* 0040bd88 CMP dword ptr [EAX*0x4 + 0x4172e8],0x0 */
        uint32_t ad_ = (c->r[0] * 4u + 0x4172e8u);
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
    {   /* 0040bd90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bd91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] * 4u + 0x4172e8u);  /* 0040bd92 LEA EDI,dword ptr [EAX*0x4 + 0x4172e8] */
    c->r[3] = 0x1000u;  /* 0040bd99 MOV EBX,0x1000 */
    if (!c->eflags_zf) { c->eip = 0x40bd9eu; recomp_jump(c, 0x40bdc0u); return; }  /* 0040bd9e JNE 0x40bdc0 */
    c->eip = 0x40bd9eu; recomp_jump(c, 0x40bda0u); return;
}
void fn_0040bda0(X86 *RECOMP_CTX c) {
    {   /* 0040bda0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bda1 CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40bda6u);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40bda6u) return;
    }
    c->eip = 0x40bda1u; recomp_jump(c, 0x40bda6u); return;
}
void fn_0040bda6(X86 *RECOMP_CTX c) {
    {   /* 0040bda6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bda8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0040bda9 MOV dword ptr [EDI],EAX */
    if (!c->eflags_zf) { c->eip = 0x40bdabu; recomp_jump(c, 0x40bdc0u); return; }  /* 0040bdab JNE 0x40bdc0 */
    c->eip = 0x40bdabu; recomp_jump(c, 0x40bdadu); return;
}
void fn_0040bdad(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x14u);  /* 0040bdad LEA EAX,dword ptr [ESI + 0x14] */
    {   /* 0040bdb0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0040bdb2 MOV dword ptr [ESI + 0x8],EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0040bdb5 MOV dword ptr [ESI],EAX */
    {   /* 0040bdb7 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0040bdb8 MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0040bdbb MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x40bdbeu; recomp_jump(c, 0x40bdcdu); return;  /* 0040bdbe JMP 0x40bdcd */
}
void fn_0040bdc0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0040bdc0 MOV EDI,dword ptr [EDI] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0040bdc2 MOV dword ptr [ESI + 0x18],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0040bdc5 MOV dword ptr [ESI + 0x8],EDI */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0040bdc8 MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0040bdca MOV dword ptr [ESI + 0x4],EBX */
    {   /* 0040bdcd OR word ptr [ESI + 0xc],0x1102 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t r_ = (rd16(ad_) | 0x1102u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bdd3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bdd5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040bdd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040bdd7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040bdd8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040bdd9 RET */
}
void fn_0040bdcd(X86 *RECOMP_CTX c) {
    {   /* 0040bdcd OR word ptr [ESI + 0xc],0x1102 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t r_ = (rd16(ad_) | 0x1102u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bdd3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bdd5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040bdd6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040bdd7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040bdd8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040bdd9 RET */
}
void fn_0040bdda(X86 *RECOMP_CTX c) {
    {   /* 0040bdda XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bddc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040bddd RET */
}
void fn_0040bdde(X86 *RECOMP_CTX c) {
    {   /* 0040bdde CMP dword ptr [ESP + 0x4],0x0 */
        uint32_t ad_ = (c->r[4] + 0x4u);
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
    {   /* 0040bde3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x40bde4u; recomp_jump(c, 0x40be08u); return; }  /* 0040bde4 JE 0x40be08 */
    c->eip = 0x40bde4u; recomp_jump(c, 0x40bde6u); return;
}
void fn_0040bde6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0040bde6 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0040bdea TEST byte ptr [ESI + 0xd],0x10 */
        uint32_t r_ = (rd8((c->r[6] + 0xdu)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40bdeeu; recomp_jump(c, 0x40be19u); return; }  /* 0040bdee JE 0x40be19 */
    c->eip = 0x40bdeeu; recomp_jump(c, 0x40bdf0u); return;
}
void fn_0040bdf0(X86 *RECOMP_CTX c) {
    {   /* 0040bdf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040bdf1 CALL 0x407d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x40bdf6u);
        recomp_call(c, 0x407d60u);
        if (c->eip != 0x40bdf6u) return;
    }
    c->eip = 0x40bdf1u; recomp_jump(c, 0x40bdf6u); return;
}
void fn_0040bdf6(X86 *RECOMP_CTX c) {
    {   /* 0040bdf6 AND byte ptr [ESI + 0xd],0xee */
        uint32_t ad_ = (c->r[6] + 0xdu);
        uint32_t r_ = (rd8(ad_) & 0xeeu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bdfa AND dword ptr [ESI + 0x18],0x0 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040bdfe AND dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040be01 AND dword ptr [ESI + 0x8],0x0 */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040be05 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040be06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040be07 RET */
}
void fn_0040be08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0040be08 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0040be0c TEST byte ptr [EAX + 0xd],0x10 */
        uint32_t r_ = (rd8((c->r[0] + 0xdu)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40be10u; recomp_jump(c, 0x40be19u); return; }  /* 0040be10 JE 0x40be19 */
    c->eip = 0x40be10u; recomp_jump(c, 0x40be12u); return;
}
void fn_0040be12(X86 *RECOMP_CTX c) {
    {   /* 0040be12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040be13 CALL 0x407d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x40be18u);
        recomp_call(c, 0x407d60u);
        if (c->eip != 0x40be18u) return;
    }
    c->eip = 0x40be13u; recomp_jump(c, 0x40be18u); return;
}
void fn_0040be18(X86 *RECOMP_CTX c) {
    {   /* 0040be18 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040be19 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040be1a RET */
}
void fn_0040be19(X86 *RECOMP_CTX c) {
    {   /* 0040be19 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040be1a RET */
}
void fn_0040c5e4(X86 *RECOMP_CTX c) {
    {   /* 0040c5e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040c5e5 MOV EBP,ESP */
    {   /* 0040c5e7 SUB ESP,0x8 */
        uint32_t a_ = c->r[4], b_ = 0x8u;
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
    {   /* 0040c5ea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c5eb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c5ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c5ed PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eflags_df = 0;  /* 0040c5ee CLD */
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040c5ef MOV EBX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040c5f2 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040c5f5 TEST dword ptr [EAX + 0x4],0x6 */
        uint32_t r_ = (rd32((c->r[0] + 0x4u)) & 0x6u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40c5fcu; recomp_jump(c, 0x40c684u); return; }  /* 0040c5fc JNE 0x40c684 */
    c->eip = 0x40c5fcu; recomp_jump(c, 0x40c602u); return;
}
void fn_0040c602(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 0040c602 MOV dword ptr [EBP + -0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0040c605 MOV EAX,dword ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040c608 MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = (c->r[5] + 0xfffffff8u);  /* 0040c60b LEA EAX,dword ptr [EBP + -0x8] */
    wr32((c->r[3] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040c60e MOV dword ptr [EBX + -0x4],EAX */
    c->r[6] = rd32((c->r[3] + 0xcu));  /* 0040c611 MOV ESI,dword ptr [EBX + 0xc] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0040c614 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0040c617 CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40c61au; recomp_jump(c, 0x40c67du); return; }  /* 0040c61a JE 0x40c67d */
    c->eip = 0x40c61au; recomp_jump(c, 0x40c61cu); return;
}
void fn_0040c617(X86 *RECOMP_CTX c) {
    {   /* 0040c617 CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40c61au; recomp_jump(c, 0x40c67du); return; }  /* 0040c61a JE 0x40c67d */
    c->eip = 0x40c61au; recomp_jump(c, 0x40c61cu); return;
}
void fn_0040c61c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 0040c61c LEA ECX,dword ptr [ESI + ESI*0x2] */
    {   /* 0040c61f CMP dword ptr [EDI + ECX*0x4 + 0x4],0x0 */
        uint32_t ad_ = (c->r[7] + c->r[1] * 4u + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x40c624u; recomp_jump(c, 0x40c66bu); return; }  /* 0040c624 JE 0x40c66b */
    c->eip = 0x40c624u; recomp_jump(c, 0x40c626u); return;
}
void fn_0040c626(X86 *RECOMP_CTX c) {
    {   /* 0040c626 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c627 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[3] + 0x10u);  /* 0040c628 LEA EBP,dword ptr [EBX + 0x10] */
    {   /* 0040c62b CALL dword ptr [EDI + ECX*0x4 + 0x4] */
        uint32_t t_ = rd32((c->r[7] + c->r[1] * 4u + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x40c62fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40c62fu) return;
    }
    c->eip = 0x40c62bu; recomp_jump(c, 0x40c62fu); return;
}
void fn_0040c62f(X86 *RECOMP_CTX c) {
    {   /* 0040c62f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040c630 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040c631 MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0040c634 OR EAX,EAX */
        uint32_t r_ = (c->r[0] | c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40c636u; recomp_jump(c, 0x40c66bu); return; }  /* 0040c636 JE 0x40c66b */
    c->eip = 0x40c636u; recomp_jump(c, 0x40c638u); return;
}
void fn_0040c638(X86 *RECOMP_CTX c) {
    if (c->eflags_sf) { c->eip = 0x40c638u; recomp_jump(c, 0x40c676u); return; }  /* 0040c638 JS 0x40c676 */
    c->eip = 0x40c638u; recomp_jump(c, 0x40c63au); return;
}
void fn_0040c63a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0040c63a MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0040c63d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c63e CALL 0x406410 */
        c->r[4] -= 4; wr32(c->r[4], 0x40c643u);
        recomp_call(c, 0x406410u);
        if (c->eip != 0x40c643u) return;
    }
    c->eip = 0x40c63eu; recomp_jump(c, 0x40c643u); return;
}
void fn_0040c643(X86 *RECOMP_CTX c) {
    {   /* 0040c643 ADD ESP,0x4 */
        uint32_t a_ = c->r[4], b_ = 0x4u;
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
    c->r[5] = (c->r[3] + 0x10u);  /* 0040c646 LEA EBP,dword ptr [EBX + 0x10] */
    {   /* 0040c649 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c64a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c64b CALL 0x406452 */
        c->r[4] -= 4; wr32(c->r[4], 0x40c650u);
        recomp_call(c, 0x406452u);
        if (c->eip != 0x40c650u) return;
    }
    c->eip = 0x40c64bu; recomp_jump(c, 0x40c650u); return;
}
void fn_0040c650(X86 *RECOMP_CTX c) {
    {   /* 0040c650 ADD ESP,0x8 */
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
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 0040c653 LEA ECX,dword ptr [ESI + ESI*0x2] */
    {   /* 0040c656 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0x8u));  /* 0040c658 MOV EAX,dword ptr [EDI + ECX*0x4 + 0x8] */
    {   /* 0040c65c CALL 0x4064e6 */
        c->r[4] -= 4; wr32(c->r[4], 0x40c661u);
        recomp_call(c, 0x4064e6u);
        if (c->eip != 0x40c661u) return;
    }
    c->eip = 0x40c65cu; recomp_jump(c, 0x40c661u); return;
}
void fn_0040c661(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u));  /* 0040c661 MOV EAX,dword ptr [EDI + ECX*0x4] */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[0]));  /* 0040c664 MOV dword ptr [EBX + 0xc],EAX */
    {   /* 0040c667 CALL dword ptr [EDI + ECX*0x4 + 0x8] */
        uint32_t t_ = rd32((c->r[7] + c->r[1] * 4u + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x40c66bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40c66bu) return;
    }
    c->eip = 0x40c667u; recomp_jump(c, 0x40c66bu); return;
}
void fn_0040c66b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0040c66b MOV EDI,dword ptr [EBX + 0x8] */
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 0040c66e LEA ECX,dword ptr [ESI + ESI*0x2] */
    c->r[6] = rd32((c->r[7] + c->r[1] * 4u));  /* 0040c671 MOV ESI,dword ptr [EDI + ECX*0x4] */
    c->eip = 0x40c674u; recomp_jump(c, 0x40c617u); return;  /* 0040c674 JMP 0x40c617 */
}
void fn_0040c676(X86 *RECOMP_CTX c) {
    c->r[0] = 0x0u;  /* 0040c676 MOV EAX,0x0 */
    c->eip = 0x40c67bu; recomp_jump(c, 0x40c699u); return;  /* 0040c67b JMP 0x40c699 */
}
void fn_0040c67d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0040c67d MOV EAX,0x1 */
    c->eip = 0x40c682u; recomp_jump(c, 0x40c699u); return;  /* 0040c682 JMP 0x40c699 */
}
void fn_0040c684(X86 *RECOMP_CTX c) {
    {   /* 0040c684 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[3] + 0x10u);  /* 0040c685 LEA EBP,dword ptr [EBX + 0x10] */
    {   /* 0040c688 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c68a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040c68b CALL 0x406452 */
        c->r[4] -= 4; wr32(c->r[4], 0x40c690u);
        recomp_call(c, 0x406452u);
        if (c->eip != 0x40c690u) return;
    }
    c->eip = 0x40c68bu; recomp_jump(c, 0x40c690u); return;
}
void fn_0040c690(X86 *RECOMP_CTX c) {
    {   /* 0040c690 ADD ESP,0x8 */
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
    {   /* 0040c693 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x1u;  /* 0040c694 MOV EAX,0x1 */
    {   /* 0040c699 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040c69a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040c69b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040c69c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0040c69d MOV ESP,EBP */
    {   /* 0040c69f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040c6a0 RET */
}
void fn_0040c699(X86 *RECOMP_CTX c) {
    {   /* 0040c699 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040c69a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040c69b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040c69c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0040c69d MOV ESP,EBP */
    {   /* 0040c69f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040c6a0 RET */
}
void fn_0040cd47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0040cd47 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0040cd4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cd4c PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cd4e CDQ */
    {   /* 0040cd4f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    idiv32(c, (uint32_t)(c->r[1]), 0x40cd50u);  /* 0040cd50 IDIV ECX */
    {   /* 0040cd52 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0040cd54 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0040cd56 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cd5a CDQ */
    idiv32(c, (uint32_t)(c->r[1]), 0x40cd5bu);  /* 0040cd5b IDIV ECX */
    {   /* 0040cd5d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0040cd5e MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0040cd62 SUB ECX,EDX */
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
    {   /* 0040cd64 OR EDX,0xffffffff */
        uint32_t r_ = (c->r[2] | 0xffffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0040cd67 SHL EDX,CL */
    c->r[2] = ~c->r[2];  /* 0040cd69 NOT EDX */
    {   /* 0040cd6b TEST dword ptr [EAX + ESI*0x4],EDX */
        uint32_t r_ = (rd32((c->r[0] + c->r[6] * 4u)) & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40cd6eu; recomp_jump(c, 0x40cd8cu); return; }  /* 0040cd6e JNE 0x40cd8c */
    c->eip = 0x40cd6eu; recomp_jump(c, 0x40cd70u); return;
}
void fn_0040cd70(X86 *RECOMP_CTX c) {
    {   /* 0040cd70 INC ESI */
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
    {   /* 0040cd71 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40cd74u; recomp_jump(c, 0x40cd87u); return; }  /* 0040cd74 JGE 0x40cd87 */
    c->eip = 0x40cd74u; recomp_jump(c, 0x40cd76u); return;
}
void fn_0040cd76(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[6] * 4u);  /* 0040cd76 LEA EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 0040cd79 CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40cd7cu; recomp_jump(c, 0x40cd8cu); return; }  /* 0040cd7c JNE 0x40cd8c */
    c->eip = 0x40cd7cu; recomp_jump(c, 0x40cd7eu); return;
}
void fn_0040cd79(X86 *RECOMP_CTX c) {
    {   /* 0040cd79 CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40cd7cu; recomp_jump(c, 0x40cd8cu); return; }  /* 0040cd7c JNE 0x40cd8c */
    c->eip = 0x40cd7cu; recomp_jump(c, 0x40cd7eu); return;
}
void fn_0040cd7e(X86 *RECOMP_CTX c) {
    {   /* 0040cd7e INC ESI */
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
    {   /* 0040cd7f ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0040cd82 CMP ESI,0x3 */
        uint32_t a_ = c->r[6], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40cd85u; recomp_jump(c, 0x40cd79u); return; }  /* 0040cd85 JL 0x40cd79 */
    c->eip = 0x40cd85u; recomp_jump(c, 0x40cd87u); return;
}
void fn_0040cd87(X86 *RECOMP_CTX c) {
    {   /* 0040cd87 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cd89 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040cd8a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040cd8b RET */
}
void fn_0040cd8c(X86 *RECOMP_CTX c) {
    {   /* 0040cd8c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040cd8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040cd8f RET */
}
void fn_0040cd90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0040cd90 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0040cd94 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cd95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cd96 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cd97 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0040cd99 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cd9d CDQ */
    {   /* 0040cd9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    idiv32(c, (uint32_t)(c->r[1]), 0x40cd9fu);  /* 0040cd9f IDIV ECX */
    c->r[6] = c->r[0];  /* 0040cda1 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0040cda3 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cda7 CDQ */
    idiv32(c, (uint32_t)(c->r[1]), 0x40cda8u);  /* 0040cda8 IDIV ECX */
    c->r[7] = (c->r[3] + c->r[6] * 4u);  /* 0040cdaa LEA EDI,dword ptr [EBX + ESI*0x4] */
    {   /* 0040cdad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdae PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdb0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040cdb1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdb3 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040cdb4 SUB ECX,EDX */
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
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040cdb6 SHL EAX,CL */
    {   /* 0040cdb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdb9 PUSH dword ptr [EDI] */
        uint32_t v_ = rd32(c->r[7]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdbb CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cdc0u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40cdc0u) return;
    }
    c->eip = 0x40cdbbu; recomp_jump(c, 0x40cdc0u); return;
}
void fn_0040cdc0(X86 *RECOMP_CTX c) {
    {   /* 0040cdc0 ADD ESP,0xc */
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
    {   /* 0040cdc3 DEC ESI */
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
    if (c->eflags_sf) { c->eip = 0x40cdc4u; recomp_jump(c, 0x40cde2u); return; }  /* 0040cdc4 JS 0x40cde2 */
    c->eip = 0x40cdc4u; recomp_jump(c, 0x40cdc6u); return;
}
void fn_0040cdc6(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + c->r[6] * 4u);  /* 0040cdc6 LEA EDI,dword ptr [EBX + ESI*0x4] */
    {   /* 0040cdc9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40cdcbu; recomp_jump(c, 0x40cde2u); return; }  /* 0040cdcb JE 0x40cde2 */
    c->eip = 0x40cdcbu; recomp_jump(c, 0x40cdcdu); return;
}
void fn_0040cdc9(X86 *RECOMP_CTX c) {
    {   /* 0040cdc9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40cdcbu; recomp_jump(c, 0x40cde2u); return; }  /* 0040cdcb JE 0x40cde2 */
    c->eip = 0x40cdcbu; recomp_jump(c, 0x40cdcdu); return;
}
void fn_0040cdcd(X86 *RECOMP_CTX c) {
    {   /* 0040cdcd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdd0 PUSH dword ptr [EDI] */
        uint32_t v_ = rd32(c->r[7]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdd2 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cdd7u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40cdd7u) return;
    }
    c->eip = 0x40cdd2u; recomp_jump(c, 0x40cdd7u); return;
}
void fn_0040cdd7(X86 *RECOMP_CTX c) {
    {   /* 0040cdd7 ADD ESP,0xc */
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
    {   /* 0040cdda DEC ESI */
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
    {   /* 0040cddb SUB EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 0040cdde TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40cde0u; recomp_jump(c, 0x40cdc9u); return; }  /* 0040cde0 JGE 0x40cdc9 */
    c->eip = 0x40cde0u; recomp_jump(c, 0x40cde2u); return;
}
void fn_0040cde2(X86 *RECOMP_CTX c) {
    {   /* 0040cde2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040cde3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040cde4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040cde5 RET */
}
void fn_0040cde6(X86 *RECOMP_CTX c) {
    {   /* 0040cde6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040cde7 MOV EBP,ESP */
    {   /* 0040cde9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040cdeb MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040cdee PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0xffffffffu);  /* 0040cdf1 LEA EDI,dword ptr [EAX + -0x1] */
    {   /* 0040cdf4 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cdf6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040cdf7 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[7] + 0x1u);  /* 0040cdfb LEA EBX,dword ptr [EDI + 0x1] */
    {   /* 0040cdfe PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[3];  /* 0040ce00 MOV EAX,EBX */
    {   /* 0040ce02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040ce03 CDQ */
    idiv32(c, (uint32_t)(c->r[1]), 0x40ce04u);  /* 0040ce04 IDIV ECX */
    {   /* 0040ce06 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0040ce08 MOV ECX,EAX */
    c->r[0] = c->r[3];  /* 0040ce0a MOV EAX,EBX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040ce0c CDQ */
    idiv32(c, (uint32_t)(c->r[6]), 0x40ce0du);  /* 0040ce0d IDIV ESI */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040ce0f MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040ce12 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040ce13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 0040ce15 MOV dword ptr [EBP + -0x8],ECX */
    c->r[0] = (c->r[0] + c->r[1] * 4u);  /* 0040ce18 LEA EAX,dword ptr [EAX + ECX*0x4] */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040ce1b MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0040ce1e SUB ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 0040ce20 POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    c->r[1] = c->r[6];  /* 0040ce21 MOV ECX,ESI */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0040ce23 SHL EDX,CL */
    {   /* 0040ce25 TEST dword ptr [EAX],EDX */
        uint32_t r_ = (rd32(c->r[0]) & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ce27u; recomp_jump(c, 0x40ce4au); return; }  /* 0040ce27 JE 0x40ce4a */
    c->eip = 0x40ce27u; recomp_jump(c, 0x40ce29u); return;
}
void fn_0040ce29(X86 *RECOMP_CTX c) {
    {   /* 0040ce29 INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ce2a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce2b PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce2e CALL 0x40cd47 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ce33u);
        recomp_call(c, 0x40cd47u);
        if (c->eip != 0x40ce33u) return;
    }
    c->eip = 0x40ce2eu; recomp_jump(c, 0x40ce33u); return;
}
void fn_0040ce33(X86 *RECOMP_CTX c) {
    {   /* 0040ce33 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ce34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ce36 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40ce37u; recomp_jump(c, 0x40ce47u); return; }  /* 0040ce37 JNE 0x40ce47 */
    c->eip = 0x40ce37u; recomp_jump(c, 0x40ce39u); return;
}
void fn_0040ce39(X86 *RECOMP_CTX c) {
    {   /* 0040ce39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce3a PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce3d CALL 0x40cd90 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ce42u);
        recomp_call(c, 0x40cd90u);
        if (c->eip != 0x40ce42u) return;
    }
    c->eip = 0x40ce3du; recomp_jump(c, 0x40ce42u); return;
}
void fn_0040ce42(X86 *RECOMP_CTX c) {
    {   /* 0040ce42 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040ce43 MOV dword ptr [EBP + -0x4],EAX */
    {   /* 0040ce46 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ce47 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040ce4a OR EDX,0xffffffff */
        uint32_t r_ = (c->r[2] | 0xffffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0040ce4d MOV ECX,ESI */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0040ce4f SHL EDX,CL */
    {   /* 0040ce51 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce53 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ce54 AND dword ptr [EAX],EDX */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & c->r[2]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040ce56 MOV EAX,dword ptr [EBP + -0x8] */
    {   /* 0040ce59 INC EAX */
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
    {   /* 0040ce5a CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce6au); return; }  /* 0040ce5c JGE 0x40ce6a */
    c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce5eu); return;
}
void fn_0040ce47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ce47 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040ce4a OR EDX,0xffffffff */
        uint32_t r_ = (c->r[2] | 0xffffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0040ce4d MOV ECX,ESI */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0040ce4f SHL EDX,CL */
    {   /* 0040ce51 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce53 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ce54 AND dword ptr [EAX],EDX */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & c->r[2]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040ce56 MOV EAX,dword ptr [EBP + -0x8] */
    {   /* 0040ce59 INC EAX */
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
    {   /* 0040ce5a CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce6au); return; }  /* 0040ce5c JGE 0x40ce6a */
    c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce5eu); return;
}
void fn_0040ce4a(X86 *RECOMP_CTX c) {
    {   /* 0040ce4a OR EDX,0xffffffff */
        uint32_t r_ = (c->r[2] | 0xffffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0040ce4d MOV ECX,ESI */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0040ce4f SHL EDX,CL */
    {   /* 0040ce51 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce53 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ce54 AND dword ptr [EAX],EDX */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & c->r[2]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040ce56 MOV EAX,dword ptr [EBP + -0x8] */
    {   /* 0040ce59 INC EAX */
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
    {   /* 0040ce5a CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce6au); return; }  /* 0040ce5c JGE 0x40ce6a */
    c->eip = 0x40ce5cu; recomp_jump(c, 0x40ce5eu); return;
}
void fn_0040ce5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0040ce5e MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0040ce61 SUB ECX,EAX */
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
    c->r[7] = (c->r[2] + c->r[0] * 4u);  /* 0040ce63 LEA EDI,dword ptr [EDX + EAX*0x4] */
    {   /* 0040ce66 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0040ce68 STOSD.REP */
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040ce6a MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040ce6d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040ce6e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040ce6f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040ce70 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ce71 RET */
}
void fn_0040ce6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040ce6a MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040ce6d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040ce6e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040ce6f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040ce70 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ce71 RET */
}
void fn_0040ce72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0040ce72 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0040ce76 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0040ce7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce7b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ce7d SUB ECX,EAX */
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
    {   /* 0040ce7f POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
L_0040ce80: ;
    c->r[6] = rd32(c->r[0]);  /* 0040ce80 MOV ESI,dword ptr [EAX] */
    wr32((c->r[1] + c->r[0]), (uint32_t)(c->r[6]));  /* 0040ce82 MOV dword ptr [ECX + EAX*0x1],ESI */
    {   /* 0040ce85 ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0040ce88 DEC EDX */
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
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040ce80; }  /* 0040ce89 JNE 0x40ce80 */
    c->eip = 0x40ce89u; recomp_jump(c, 0x40ce8bu); return;
}
void fn_0040ce80(X86 *RECOMP_CTX c) {
L_0040ce80: ;
    c->r[6] = rd32(c->r[0]);  /* 0040ce80 MOV ESI,dword ptr [EAX] */
    wr32((c->r[1] + c->r[0]), (uint32_t)(c->r[6]));  /* 0040ce82 MOV dword ptr [ECX + EAX*0x1],ESI */
    {   /* 0040ce85 ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0040ce88 DEC EDX */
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
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040ce80; }  /* 0040ce89 JNE 0x40ce80 */
    c->eip = 0x40ce89u; recomp_jump(c, 0x40ce8bu); return;
}
void fn_0040ce8b(X86 *RECOMP_CTX c) {
    {   /* 0040ce8b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ce8c RET */
}
void fn_0040ce8d(X86 *RECOMP_CTX c) {
    {   /* 0040ce8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0040ce8e MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0040ce92 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    stosd(c);  /* 0040ce94 STOSD */
    stosd(c);  /* 0040ce95 STOSD */
    stosd(c);  /* 0040ce96 STOSD */
    {   /* 0040ce97 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ce98 RET */
}
void fn_0040ce99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040ce99 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040ce9d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ce9f CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40cea2u; recomp_jump(c, 0x40ceb1u); return; }  /* 0040cea2 JNE 0x40ceb1 */
    c->eip = 0x40cea2u; recomp_jump(c, 0x40cea4u); return;
}
void fn_0040ce9f(X86 *RECOMP_CTX c) {
    {   /* 0040ce9f CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40cea2u; recomp_jump(c, 0x40ceb1u); return; }  /* 0040cea2 JNE 0x40ceb1 */
    c->eip = 0x40cea2u; recomp_jump(c, 0x40cea4u); return;
}
void fn_0040cea4(X86 *RECOMP_CTX c) {
    {   /* 0040cea4 INC ECX */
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
    {   /* 0040cea5 ADD EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0040cea8 CMP ECX,0x3 */
        uint32_t a_ = c->r[1], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40ceabu; recomp_jump(c, 0x40ce9fu); return; }  /* 0040ceab JL 0x40ce9f */
    c->eip = 0x40ceabu; recomp_jump(c, 0x40ceadu); return;
}
void fn_0040cead(X86 *RECOMP_CTX c) {
    {   /* 0040cead PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ceaf POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ceb0 RET */
}
void fn_0040ceb1(X86 *RECOMP_CTX c) {
    {   /* 0040ceb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040ceb3 RET */
}
void fn_0040ceb4(X86 *RECOMP_CTX c) {
    {   /* 0040ceb4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040ceb5 MOV EBP,ESP */
    {   /* 0040ceb7 SUB ESP,0xc */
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ceba MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040cebd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cebe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cebf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cec0 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0040cec2 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0040cec5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040cec6 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cec9 CDQ */
    c->r[1] = c->r[3];  /* 0040ceca MOV ECX,EBX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x3u));  /* 0040cecc MOV dword ptr [EBP + -0x4],0x3 */
    idiv32(c, (uint32_t)(c->r[1]), 0x40ced3u);  /* 0040ced3 IDIV ECX */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 0040ced5 MOV dword ptr [EBP + -0xc],EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ced8 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0040cedb CDQ */
    idiv32(c, (uint32_t)(c->r[1]), 0x40cedcu);  /* 0040cedc IDIV ECX */
    {   /* 0040cede AND dword ptr [EBP + 0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0040cee2 MOV ECX,EDX */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0040cee4 SHL ESI,CL */
    {   /* 0040cee6 SUB EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[6] = ~c->r[6];  /* 0040cee8 NOT ESI */
L_0040ceea: ;
    c->r[0] = rd32(c->r[7]);  /* 0040ceea MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[0];  /* 0040ceec MOV ECX,EAX */
    {   /* 0040ceee AND ECX,ESI */
        uint32_t r_ = (c->r[1] & c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 0040cef0 MOV dword ptr [EBP + -0x8],ECX */
    c->r[1] = c->r[2];  /* 0040cef3 MOV ECX,EDX */
    c->r[0] = shr32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040cef5 SHR EAX,CL */
    {   /* 0040cef7 OR EAX,dword ptr [EBP + 0xc] */
        uint32_t r_ = (c->r[0] | rd32((c->r[5] + 0xcu))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0040cefa MOV dword ptr [EDI],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040cefc MOV EAX,dword ptr [EBP + -0x8] */
    c->r[1] = c->r[3];  /* 0040ceff MOV ECX,EBX */
    {   /* 0040cf01 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040cf04 SHL EAX,CL */
    {   /* 0040cf06 DEC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040cf09 MOV dword ptr [EBP + 0xc],EAX */
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040ceea; }  /* 0040cf0c JNE 0x40ceea */
    c->eip = 0x40cf0cu; recomp_jump(c, 0x40cf0eu); return;
}
void fn_0040ceea(X86 *RECOMP_CTX c) {
L_0040ceea: ;
    c->r[0] = rd32(c->r[7]);  /* 0040ceea MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[0];  /* 0040ceec MOV ECX,EAX */
    {   /* 0040ceee AND ECX,ESI */
        uint32_t r_ = (c->r[1] & c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 0040cef0 MOV dword ptr [EBP + -0x8],ECX */
    c->r[1] = c->r[2];  /* 0040cef3 MOV ECX,EDX */
    c->r[0] = shr32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040cef5 SHR EAX,CL */
    {   /* 0040cef7 OR EAX,dword ptr [EBP + 0xc] */
        uint32_t r_ = (c->r[0] | rd32((c->r[5] + 0xcu))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0040cefa MOV dword ptr [EDI],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040cefc MOV EAX,dword ptr [EBP + -0x8] */
    c->r[1] = c->r[3];  /* 0040ceff MOV ECX,EBX */
    {   /* 0040cf01 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0040cf04 SHL EAX,CL */
    {   /* 0040cf06 DEC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040cf09 MOV dword ptr [EBP + 0xc],EAX */
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040ceea; }  /* 0040cf0c JNE 0x40ceea */
    c->eip = 0x40cf0cu; recomp_jump(c, 0x40cf0eu); return;
}
void fn_0040cf0e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xfffffff4u));  /* 0040cf0e MOV EDI,dword ptr [EBP + -0xc] */
    {   /* 0040cf11 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cf13 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[6] = c->r[7];  /* 0040cf14 MOV ESI,EDI */
    {   /* 0040cf16 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cf18 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[6] = shl32_f(c, c->r[6], 0x2u);  /* 0040cf19 SHL ESI,0x2 */
    {   /* 0040cf1c CMP EBX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40cf1eu; recomp_jump(c, 0x40cf2fu); return; }  /* 0040cf1e JL 0x40cf2f */
    c->eip = 0x40cf1eu; recomp_jump(c, 0x40cf20u); return;
}
void fn_0040cf1c(X86 *RECOMP_CTX c) {
    {   /* 0040cf1c CMP EBX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40cf1eu; recomp_jump(c, 0x40cf2fu); return; }  /* 0040cf1e JL 0x40cf2f */
    c->eip = 0x40cf1eu; recomp_jump(c, 0x40cf20u); return;
}
void fn_0040cf20(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0040cf20 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[0] = c->r[1];  /* 0040cf23 MOV EAX,ECX */
    {   /* 0040cf25 SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->r[0] = rd32((c->r[0] + c->r[2]));  /* 0040cf27 MOV EAX,dword ptr [EAX + EDX*0x1] */
    wr32((c->r[1] + c->r[2]), (uint32_t)(c->r[0]));  /* 0040cf2a MOV dword ptr [ECX + EDX*0x1],EAX */
    c->eip = 0x40cf2du; recomp_jump(c, 0x40cf36u); return;  /* 0040cf2d JMP 0x40cf36 */
}
void fn_0040cf2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040cf2f MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040cf32 AND dword ptr [ECX + EAX*0x1],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0]);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040cf36 DEC EBX */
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
    {   /* 0040cf37 SUB ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    if (!c->eflags_sf) { c->eip = 0x40cf3au; recomp_jump(c, 0x40cf1cu); return; }  /* 0040cf3a JNS 0x40cf1c */
    c->eip = 0x40cf3au; recomp_jump(c, 0x40cf3cu); return;
}
void fn_0040cf36(X86 *RECOMP_CTX c) {
    {   /* 0040cf36 DEC EBX */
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
    {   /* 0040cf37 SUB ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    if (!c->eflags_sf) { c->eip = 0x40cf3au; recomp_jump(c, 0x40cf1cu); return; }  /* 0040cf3a JNS 0x40cf1c */
    c->eip = 0x40cf3au; recomp_jump(c, 0x40cf3cu); return;
}
void fn_0040cf3c(X86 *RECOMP_CTX c) {
    {   /* 0040cf3c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040cf3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040cf3e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040cf3f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040cf40 RET */
}
void fn_0040cf41(X86 *RECOMP_CTX c) {
    {   /* 0040cf41 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040cf42 MOV EBP,ESP */
    {   /* 0040cf44 SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040cf47 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040cf4a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cf4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cf4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0xau)));  /* 0040cf4d MOVZX ECX,word ptr [EAX + 0xa] */
    c->r[3] = c->r[1];  /* 0040cf51 MOV EBX,ECX */
    {   /* 0040cf53 AND ECX,0x8000 */
        uint32_t r_ = (c->r[1] & 0x8000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[1]));  /* 0040cf59 MOV dword ptr [EBP + 0x8],ECX */
    c->r[1] = rd32((c->r[0] + 0x6u));  /* 0040cf5c MOV ECX,dword ptr [EAX + 0x6] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[1]));  /* 0040cf5f MOV dword ptr [EBP + -0xc],ECX */
    c->r[1] = rd32((c->r[0] + 0x2u));  /* 0040cf62 MOV ECX,dword ptr [EAX + 0x2] */
    c->r[0] = (uint32_t)(rd16(c->r[0]));  /* 0040cf65 MOVZX EAX,word ptr [EAX] */
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0040cf68 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 0040cf6b AND EBX,0x7fff */
        uint32_t r_ = (c->r[3] & 0x7fffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040cf71 SUB EBX,0x3fff */
        uint32_t a_ = c->r[3], b_ = 0x3fffu;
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
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 0040cf77 MOV dword ptr [EBP + -0x8],ECX */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0040cf7a SHL EAX,0x10 */
    {   /* 0040cf7d CMP EBX,0xffffc001 */
        uint32_t a_ = c->r[3], b_ = 0xffffc001u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040cf83 MOV dword ptr [EBP + -0x4],EAX */
    if (!c->eflags_zf) { c->eip = 0x40cf86u; recomp_jump(c, 0x40cfaeu); return; }  /* 0040cf86 JNE 0x40cfae */
    c->eip = 0x40cf86u; recomp_jump(c, 0x40cf88u); return;
}
void fn_0040cf88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cf88 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cf8b XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040cf8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cf8e CALL 0x40ce99 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cf93u);
        recomp_call(c, 0x40ce99u);
        if (c->eip != 0x40cf93u) return;
    }
    c->eip = 0x40cf8eu; recomp_jump(c, 0x40cf93u); return;
}
void fn_0040cf93(X86 *RECOMP_CTX c) {
    {   /* 0040cf93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040cf95 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40cf96u; recomp_jump(c, 0x40d06du); return; }  /* 0040cf96 JNE 0x40d06d */
    c->eip = 0x40cf96u; recomp_jump(c, 0x40cf9cu); return;
}
void fn_0040cf9c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cf9c LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cf9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfa0 CALL 0x40ce8d */
        c->r[4] -= 4; wr32(c->r[4], 0x40cfa5u);
        recomp_call(c, 0x40ce8du);
        if (c->eip != 0x40cfa5u) return;
    }
    c->eip = 0x40cfa0u; recomp_jump(c, 0x40cfa5u); return;
}
void fn_0040cfa5(X86 *RECOMP_CTX c) {
    {   /* 0040cfa5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040cfa6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfa8 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40cfa9u; recomp_jump(c, 0x40d06fu); return;  /* 0040cfa9 JMP 0x40d06f */
}
void fn_0040cfa6(X86 *RECOMP_CTX c) {
    {   /* 0040cfa6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfa8 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40cfa9u; recomp_jump(c, 0x40d06fu); return;  /* 0040cfa9 JMP 0x40d06f */
}
void fn_0040cfa8(X86 *RECOMP_CTX c) {
    {   /* 0040cfa8 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40cfa9u; recomp_jump(c, 0x40d06fu); return;  /* 0040cfa9 JMP 0x40d06f */
}
void fn_0040cfae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cfae LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cfb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffe8u);  /* 0040cfb2 LEA EAX,dword ptr [EBP + -0x18] */
    {   /* 0040cfb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfb6 CALL 0x40ce72 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cfbbu);
        recomp_call(c, 0x40ce72u);
        if (c->eip != 0x40cfbbu) return;
    }
    c->eip = 0x40cfb6u; recomp_jump(c, 0x40cfbbu); return;
}
void fn_0040cfbb(X86 *RECOMP_CTX c) {
    {   /* 0040cfbb PUSH dword ptr [EDI + 0x8] */
        uint32_t v_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cfbe LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cfc1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfc2 CALL 0x40cde6 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cfc7u);
        recomp_call(c, 0x40cde6u);
        if (c->eip != 0x40cfc7u) return;
    }
    c->eip = 0x40cfc2u; recomp_jump(c, 0x40cfc7u); return;
}
void fn_0040cfc7(X86 *RECOMP_CTX c) {
    {   /* 0040cfc7 ADD ESP,0x10 */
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
    {   /* 0040cfca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40cfccu; recomp_jump(c, 0x40cfcfu); return; }  /* 0040cfcc JE 0x40cfcf */
    c->eip = 0x40cfccu; recomp_jump(c, 0x40cfceu); return;
}
void fn_0040cfce(X86 *RECOMP_CTX c) {
    {   /* 0040cfce INC EBX */
        uint32_t a_ = c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0040cfcf MOV EAX,dword ptr [EDI + 0x4] */
    c->r[1] = c->r[0];  /* 0040cfd2 MOV ECX,EAX */
    {   /* 0040cfd4 SUB ECX,dword ptr [EDI + 0x8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0x8u));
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
    {   /* 0040cfd7 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40cfd9u; recomp_jump(c, 0x40cfe7u); return; }  /* 0040cfd9 JGE 0x40cfe7 */
    c->eip = 0x40cfd9u; recomp_jump(c, 0x40cfdbu); return;
}
void fn_0040cfcf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0040cfcf MOV EAX,dword ptr [EDI + 0x4] */
    c->r[1] = c->r[0];  /* 0040cfd2 MOV ECX,EAX */
    {   /* 0040cfd4 SUB ECX,dword ptr [EDI + 0x8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0x8u));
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
    {   /* 0040cfd7 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40cfd9u; recomp_jump(c, 0x40cfe7u); return; }  /* 0040cfd9 JGE 0x40cfe7 */
    c->eip = 0x40cfd9u; recomp_jump(c, 0x40cfdbu); return;
}
void fn_0040cfdb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cfdb LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cfde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cfdf CALL 0x40ce8d */
        c->r[4] -= 4; wr32(c->r[4], 0x40cfe4u);
        recomp_call(c, 0x40ce8du);
        if (c->eip != 0x40cfe4u) return;
    }
    c->eip = 0x40cfdfu; recomp_jump(c, 0x40cfe4u); return;
}
void fn_0040cfe4(X86 *RECOMP_CTX c) {
    {   /* 0040cfe4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40cfe5u; recomp_jump(c, 0x40d023u); return;  /* 0040cfe5 JMP 0x40d023 */
}
void fn_0040cfe7(X86 *RECOMP_CTX c) {
    {   /* 0040cfe7 CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40cfe9u; recomp_jump(c, 0x40d02au); return; }  /* 0040cfe9 JG 0x40d02a */
    c->eip = 0x40cfe9u; recomp_jump(c, 0x40cfebu); return;
}
void fn_0040cfeb(X86 *RECOMP_CTX c) {
    {   /* 0040cfeb SUB EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    c->r[6] = c->r[0];  /* 0040cfed MOV ESI,EAX */
    c->r[0] = (c->r[5] + 0xffffffe8u);  /* 0040cfef LEA EAX,dword ptr [EBP + -0x18] */
    {   /* 0040cff2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cff3 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cff6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040cff7 CALL 0x40ce72 */
        c->r[4] -= 4; wr32(c->r[4], 0x40cffcu);
        recomp_call(c, 0x40ce72u);
        if (c->eip != 0x40cffcu) return;
    }
    c->eip = 0x40cff7u; recomp_jump(c, 0x40cffcu); return;
}
void fn_0040cffc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040cffc LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040cfff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d000 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d001 CALL 0x40ceb4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d006u);
        recomp_call(c, 0x40ceb4u);
        if (c->eip != 0x40d006u) return;
    }
    c->eip = 0x40d001u; recomp_jump(c, 0x40d006u); return;
}
void fn_0040d006(X86 *RECOMP_CTX c) {
    {   /* 0040d006 PUSH dword ptr [EDI + 0x8] */
        uint32_t v_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d009 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d00c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d00d CALL 0x40cde6 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d012u);
        recomp_call(c, 0x40cde6u);
        if (c->eip != 0x40d012u) return;
    }
    c->eip = 0x40d00du; recomp_jump(c, 0x40d012u); return;
}
void fn_0040d012(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0040d012 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0040d015 INC EAX */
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
    {   /* 0040d016 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d017 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d01a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d01b CALL 0x40ceb4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d020u);
        recomp_call(c, 0x40ceb4u);
        if (c->eip != 0x40d020u) return;
    }
    c->eip = 0x40d01bu; recomp_jump(c, 0x40d020u); return;
}
void fn_0040d020(X86 *RECOMP_CTX c) {
    {   /* 0040d020 ADD ESP,0x20 */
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
    {   /* 0040d023 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40d025u; recomp_jump(c, 0x40cfa6u); return;  /* 0040d025 JMP 0x40cfa6 */
}
void fn_0040d023(X86 *RECOMP_CTX c) {
    {   /* 0040d023 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40d025u; recomp_jump(c, 0x40cfa6u); return;  /* 0040d025 JMP 0x40cfa6 */
}
void fn_0040d02a(X86 *RECOMP_CTX c) {
    {   /* 0040d02a CMP EBX,dword ptr [EDI] */
        uint32_t a_ = c->r[3], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40d02cu; recomp_jump(c, 0x40d056u); return; }  /* 0040d02c JL 0x40d056 */
    c->eip = 0x40d02cu; recomp_jump(c, 0x40d02eu); return;
}
void fn_0040d02e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d02e LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d031 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d032 CALL 0x40ce8d */
        c->r[4] -= 4; wr32(c->r[4], 0x40d037u);
        recomp_call(c, 0x40ce8du);
        if (c->eip != 0x40d037u) return;
    }
    c->eip = 0x40d032u; recomp_jump(c, 0x40d037u); return;
}
void fn_0040d037(X86 *RECOMP_CTX c) {
    {   /* 0040d037 PUSH dword ptr [EDI + 0xc] */
        uint32_t v_ = rd32((c->r[7] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d03a OR byte ptr [EBP + -0x9],0x80 */
        uint32_t ad_ = (c->r[5] + 0xfffffff7u);
        uint32_t r_ = (rd8(ad_) | 0x80u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d03e LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d041 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d042 CALL 0x40ceb4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d047u);
        recomp_call(c, 0x40ceb4u);
        if (c->eip != 0x40d047u) return;
    }
    c->eip = 0x40d042u; recomp_jump(c, 0x40d047u); return;
}
void fn_0040d047(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 0040d047 MOV ESI,dword ptr [EDI + 0x14] */
    {   /* 0040d04a ADD ESP,0xc */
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
    {   /* 0040d04d ADD ESI,dword ptr [EDI] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[7]);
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
    {   /* 0040d04f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40d051u; recomp_jump(c, 0x40cfa8u); return;  /* 0040d051 JMP 0x40cfa8 */
}
void fn_0040d056(X86 *RECOMP_CTX c) {
    {   /* 0040d056 PUSH dword ptr [EDI + 0xc] */
        uint32_t v_ = rd32((c->r[7] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 0040d059 MOV ESI,dword ptr [EDI + 0x14] */
    {   /* 0040d05c AND byte ptr [EBP + -0x9],0x7f */
        uint32_t ad_ = (c->r[5] + 0xfffffff7u);
        uint32_t r_ = (rd8(ad_) & 0x7fu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d060 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d063 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d064 ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 0040d066 CALL 0x40ceb4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d06bu);
        recomp_call(c, 0x40ceb4u);
        if (c->eip != 0x40d06bu) return;
    }
    c->eip = 0x40d066u; recomp_jump(c, 0x40d06bu); return;
}
void fn_0040d06b(X86 *RECOMP_CTX c) {
    {   /* 0040d06b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d06c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d06d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d06f PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d071 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d072 SUB ECX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0xcu));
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
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0040d075 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0040d078 SHL ESI,CL */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040d07a MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0040d07d NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 0040d07f SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d081 AND ECX,0x80000000 */
        uint32_t r_ = (c->r[1] & 0x80000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d087 OR ESI,ECX */
        uint32_t r_ = (c->r[6] | c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d089 OR ESI,dword ptr [EBP + -0xc] */
        uint32_t r_ = (c->r[6] | rd32((c->r[5] + 0xfffffff4u))) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d08c CMP EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d08fu; recomp_jump(c, 0x40d09eu); return; }  /* 0040d08f JNE 0x40d09e */
    c->eip = 0x40d08fu; recomp_jump(c, 0x40d091u); return;
}
void fn_0040d06d(X86 *RECOMP_CTX c) {
    {   /* 0040d06d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d06f PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d071 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d072 SUB ECX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0xcu));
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
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0040d075 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0040d078 SHL ESI,CL */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040d07a MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0040d07d NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 0040d07f SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d081 AND ECX,0x80000000 */
        uint32_t r_ = (c->r[1] & 0x80000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d087 OR ESI,ECX */
        uint32_t r_ = (c->r[6] | c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d089 OR ESI,dword ptr [EBP + -0xc] */
        uint32_t r_ = (c->r[6] | rd32((c->r[5] + 0xfffffff4u))) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d08c CMP EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d08fu; recomp_jump(c, 0x40d09eu); return; }  /* 0040d08f JNE 0x40d09e */
    c->eip = 0x40d08fu; recomp_jump(c, 0x40d091u); return;
}
void fn_0040d06f(X86 *RECOMP_CTX c) {
    {   /* 0040d06f PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d071 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d072 SUB ECX,dword ptr [EDI + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0xcu));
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
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 0040d075 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0040d078 SHL ESI,CL */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040d07a MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0040d07d NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 0040d07f SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d081 AND ECX,0x80000000 */
        uint32_t r_ = (c->r[1] & 0x80000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d087 OR ESI,ECX */
        uint32_t r_ = (c->r[6] | c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d089 OR ESI,dword ptr [EBP + -0xc] */
        uint32_t r_ = (c->r[6] | rd32((c->r[5] + 0xfffffff4u))) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d08c CMP EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d08fu; recomp_jump(c, 0x40d09eu); return; }  /* 0040d08f JNE 0x40d09e */
    c->eip = 0x40d08fu; recomp_jump(c, 0x40d091u); return;
}
void fn_0040d091(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0040d091 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[5] + 0xfffffff8u));  /* 0040d094 MOV EDX,dword ptr [EBP + -0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[6]));  /* 0040d097 MOV dword ptr [ECX + 0x4],ESI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0040d09a MOV dword ptr [ECX],EDX */
    c->eip = 0x40d09cu; recomp_jump(c, 0x40d0a8u); return;  /* 0040d09c JMP 0x40d0a8 */
}
void fn_0040d09e(X86 *RECOMP_CTX c) {
    {   /* 0040d09e CMP EDI,0x20 */
        uint32_t a_ = c->r[7], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d0a1u; recomp_jump(c, 0x40d0a8u); return; }  /* 0040d0a1 JNE 0x40d0a8 */
    c->eip = 0x40d0a1u; recomp_jump(c, 0x40d0a3u); return;
}
void fn_0040d0a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0040d0a3 MOV ECX,dword ptr [EBP + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 0040d0a6 MOV dword ptr [ECX],ESI */
    {   /* 0040d0a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d0a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d0aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d0ab LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d0ac RET */
}
void fn_0040d0a8(X86 *RECOMP_CTX c) {
    {   /* 0040d0a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d0a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d0aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d0ab LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d0ac RET */
}
void fn_0040d0ad(X86 *RECOMP_CTX c) {
    {   /* 0040d0ad PUSH 0x416cb0 */
        uint32_t v_ = 0x416cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0b2 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0b6 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0ba CALL 0x40cf41 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d0bfu);
        recomp_call(c, 0x40cf41u);
        if (c->eip != 0x40d0bfu) return;
    }
    c->eip = 0x40d0bau; recomp_jump(c, 0x40d0bfu); return;
}
void fn_0040d0bf(X86 *RECOMP_CTX c) {
    {   /* 0040d0bf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d0c2 RET */
}
void fn_0040d0c3(X86 *RECOMP_CTX c) {
    {   /* 0040d0c3 PUSH 0x416cc8 */
        uint32_t v_ = 0x416cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0c8 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0cc PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0d0 CALL 0x40cf41 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d0d5u);
        recomp_call(c, 0x40cf41u);
        if (c->eip != 0x40d0d5u) return;
    }
    c->eip = 0x40d0d0u; recomp_jump(c, 0x40d0d5u); return;
}
void fn_0040d0d5(X86 *RECOMP_CTX c) {
    {   /* 0040d0d5 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d0d8 RET */
}
void fn_0040d0d9(X86 *RECOMP_CTX c) {
    {   /* 0040d0d9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040d0da MOV EBP,ESP */
    {   /* 0040d0dc SUB ESP,0xc */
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
    {   /* 0040d0df XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d0e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0e5 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 0040d0e8 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 0040d0eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d0ec LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d0ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0f0 CALL 0x40e925 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d0f5u);
        recomp_call(c, 0x40e925u);
        if (c->eip != 0x40d0f5u) return;
    }
    c->eip = 0x40d0f0u; recomp_jump(c, 0x40d0f5u); return;
}
void fn_0040d0f5(X86 *RECOMP_CTX c) {
    {   /* 0040d0f5 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d0f8 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d0fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d0fc CALL 0x40d0ad */
        c->r[4] -= 4; wr32(c->r[4], 0x40d101u);
        recomp_call(c, 0x40d0adu);
        if (c->eip != 0x40d101u) return;
    }
    c->eip = 0x40d0fcu; recomp_jump(c, 0x40d101u); return;
}
void fn_0040d101(X86 *RECOMP_CTX c) {
    {   /* 0040d101 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d104 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d105 RET */
}
void fn_0040d106(X86 *RECOMP_CTX c) {
    {   /* 0040d106 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040d107 MOV EBP,ESP */
    {   /* 0040d109 SUB ESP,0xc */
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
    {   /* 0040d10c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d10e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d10f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d110 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d111 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d112 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 0040d115 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 0040d118 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d119 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d11c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d11d CALL 0x40e925 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d122u);
        recomp_call(c, 0x40e925u);
        if (c->eip != 0x40d122u) return;
    }
    c->eip = 0x40d11du; recomp_jump(c, 0x40d122u); return;
}
void fn_0040d122(X86 *RECOMP_CTX c) {
    {   /* 0040d122 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d125 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d128 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d129 CALL 0x40d0c3 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d12eu);
        recomp_call(c, 0x40d0c3u);
        if (c->eip != 0x40d12eu) return;
    }
    c->eip = 0x40d129u; recomp_jump(c, 0x40d12eu); return;
}
void fn_0040d12e(X86 *RECOMP_CTX c) {
    {   /* 0040d12e ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d131 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d132 RET */
}
void fn_0040d133(X86 *RECOMP_CTX c) {
    {   /* 0040d133 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040d134 MOV EBP,ESP */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0040d136 MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0040d139 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040d13a MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0040d13d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0040d13e MOV ESI,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 0040d141 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 0040d144 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x1u);  /* 0040d145 LEA EDI,dword ptr [ESI + 0x1] */
    wr8(c->r[6], (uint8_t)(0x30u));  /* 0040d148 MOV byte ptr [ESI],0x30 */
    {   /* 0040d14b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0040d14d MOV EAX,EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40d14fu; recomp_jump(c, 0x40d170u); return; }  /* 0040d14f JLE 0x40d170 */
    c->eip = 0x40d14fu; recomp_jump(c, 0x40d151u); return;
}
void fn_0040d151(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 0040d151 MOV dword ptr [EBP + 0x8],EBX */
    {   /* 0040d154 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0040d156 MOV DL,byte ptr [ECX] */
    {   /* 0040d158 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d15au; recomp_jump(c, 0x40d162u); return; }  /* 0040d15a JE 0x40d162 */
    c->eip = 0x40d15au; recomp_jump(c, 0x40d15cu); return;
}
void fn_0040d156(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0040d156 MOV DL,byte ptr [ECX] */
    {   /* 0040d158 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d15au; recomp_jump(c, 0x40d162u); return; }  /* 0040d15a JE 0x40d162 */
    c->eip = 0x40d15au; recomp_jump(c, 0x40d15cu); return;
}
void fn_0040d15c(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[2]);  /* 0040d15c MOVSX EDX,DL */
    {   /* 0040d15f INC ECX */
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
    c->eip = 0x40d160u; recomp_jump(c, 0x40d165u); return;  /* 0040d160 JMP 0x40d165 */
}
void fn_0040d162(X86 *RECOMP_CTX c) {
    {   /* 0040d162 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d164 POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0040d165 MOV byte ptr [EAX],DL */
    {   /* 0040d167 INC EAX */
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
    {   /* 0040d168 DEC dword ptr [EBP + 0x8] */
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
    if (!c->eflags_zf) { c->eip = 0x40d16bu; recomp_jump(c, 0x40d156u); return; }  /* 0040d16b JNE 0x40d156 */
    c->eip = 0x40d16bu; recomp_jump(c, 0x40d16du); return;
}
void fn_0040d165(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[2]));  /* 0040d165 MOV byte ptr [EAX],DL */
    {   /* 0040d167 INC EAX */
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
    {   /* 0040d168 DEC dword ptr [EBP + 0x8] */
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
    if (!c->eflags_zf) { c->eip = 0x40d16bu; recomp_jump(c, 0x40d156u); return; }  /* 0040d16b JNE 0x40d156 */
    c->eip = 0x40d16bu; recomp_jump(c, 0x40d16du); return;
}
void fn_0040d16d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0040d16d MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0040d170 AND byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d173 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40d175u; recomp_jump(c, 0x40d189u); return; }  /* 0040d175 JL 0x40d189 */
    c->eip = 0x40d175u; recomp_jump(c, 0x40d177u); return;
}
void fn_0040d170(X86 *RECOMP_CTX c) {
    {   /* 0040d170 AND byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d173 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40d175u; recomp_jump(c, 0x40d189u); return; }  /* 0040d175 JL 0x40d189 */
    c->eip = 0x40d175u; recomp_jump(c, 0x40d177u); return;
}
void fn_0040d177(X86 *RECOMP_CTX c) {
    {   /* 0040d177 CMP byte ptr [ECX],0x35 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40d17au; recomp_jump(c, 0x40d189u); return; }  /* 0040d17a JL 0x40d189 */
    c->eip = 0x40d17au; recomp_jump(c, 0x40d17cu); return;
}
void fn_0040d17c(X86 *RECOMP_CTX c) {
    {   /* 0040d17c DEC EAX */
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
    {   /* 0040d17d CMP byte ptr [EAX],0x39 */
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
    if (!c->eflags_zf) { c->eip = 0x40d180u; recomp_jump(c, 0x40d187u); return; }  /* 0040d180 JNE 0x40d187 */
    c->eip = 0x40d180u; recomp_jump(c, 0x40d182u); return;
}
void fn_0040d182(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x30u));  /* 0040d182 MOV byte ptr [EAX],0x30 */
    c->eip = 0x40d185u; recomp_jump(c, 0x40d17cu); return;  /* 0040d185 JMP 0x40d17c */
}
void fn_0040d187(X86 *RECOMP_CTX c) {
    {   /* 0040d187 INC byte ptr [EAX] */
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
    {   /* 0040d189 CMP byte ptr [ESI],0x31 */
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
    if (!c->eflags_zf) { c->eip = 0x40d18cu; recomp_jump(c, 0x40d193u); return; }  /* 0040d18c JNE 0x40d193 */
    c->eip = 0x40d18cu; recomp_jump(c, 0x40d18eu); return;
}
void fn_0040d189(X86 *RECOMP_CTX c) {
    {   /* 0040d189 CMP byte ptr [ESI],0x31 */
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
    if (!c->eflags_zf) { c->eip = 0x40d18cu; recomp_jump(c, 0x40d193u); return; }  /* 0040d18c JNE 0x40d193 */
    c->eip = 0x40d18cu; recomp_jump(c, 0x40d18eu); return;
}
void fn_0040d18e(X86 *RECOMP_CTX c) {
    {   /* 0040d18e INC dword ptr [EDX + 0x4] */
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
    c->eip = 0x40d191u; recomp_jump(c, 0x40d1a5u); return;  /* 0040d191 JMP 0x40d1a5 */
}
void fn_0040d193(X86 *RECOMP_CTX c) {
    {   /* 0040d193 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d194 CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d199u);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40d199u) return;
    }
    c->eip = 0x40d194u; recomp_jump(c, 0x40d199u); return;
}
void fn_0040d199(X86 *RECOMP_CTX c) {
    {   /* 0040d199 INC EAX */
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
    {   /* 0040d19a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d19b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d19c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d19d CALL 0x4068c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d1a2u);
        recomp_call(c, 0x4068c0u);
        if (c->eip != 0x40d1a2u) return;
    }
    c->eip = 0x40d19du; recomp_jump(c, 0x40d1a2u); return;
}
void fn_0040d1a2(X86 *RECOMP_CTX c) {
    {   /* 0040d1a2 ADD ESP,0x10 */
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
    {   /* 0040d1a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d1a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d1a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040d1a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d1a9 RET */
}
void fn_0040d1a5(X86 *RECOMP_CTX c) {
    {   /* 0040d1a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d1a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d1a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040d1a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d1a9 RET */
}
void fn_0040d1aa(X86 *RECOMP_CTX c) {
    {   /* 0040d1aa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040d1ab MOV EBP,ESP */
    {   /* 0040d1ad SUB ESP,0xc */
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
    {   /* 0040d1b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x8u);  /* 0040d1b1 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 0040d1b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d1b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff4u);  /* 0040d1b6 LEA EAX,dword ptr [EBP + -0xc] */
    {   /* 0040d1b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d1ba CALL 0x40d20e */
        c->r[4] -= 4; wr32(c->r[4], 0x40d1bfu);
        recomp_call(c, 0x40d20eu);
        if (c->eip != 0x40d1bfu) return;
    }
    c->eip = 0x40d1bau; recomp_jump(c, 0x40d1bfu); return;
}
void fn_0040d1bf(X86 *RECOMP_CTX c) {
    {   /* 0040d1bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[6] = (c->r[5] + 0xfffffff4u);  /* 0040d1c0 LEA ESI,dword ptr [EBP + -0xc] */
    {   /* 0040d1c3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d1c4 PUSH 0x417400 */
        uint32_t v_ = 0x417400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d1c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d1cb PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d1cd SUB ESP,0xc */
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
    c->r[7] = c->r[4];  /* 0040d1d0 MOV EDI,ESP */
    movsd(c);  /* 0040d1d2 MOVSD */
    movsd(c);  /* 0040d1d3 MOVSD */
    movsw(c);  /* 0040d1d4 MOVSW */
    {   /* 0040d1d6 CALL 0x40edf6 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d1dbu);
        recomp_call(c, 0x40edf6u);
        if (c->eip != 0x40d1dbu) return;
    }
    c->eip = 0x40d1d6u; recomp_jump(c, 0x40d1dbu); return;
}
void fn_0040d1db(X86 *RECOMP_CTX c) {
    wr32(0x417428u, (uint32_t)(c->r[0]));  /* 0040d1db MOV dword ptr [0x417428],EAX */
    {   /* 0040d1e0 ADD ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(0x417402u));  /* 0040d1e3 MOVSX EAX,byte ptr [0x417402] */
    wr32(0x417420u, (uint32_t)(c->r[0]));  /* 0040d1ea MOV dword ptr [0x417420],EAX */
    {   /* 0040d1ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16(0x417400u));  /* 0040d1f0 MOVSX EAX,word ptr [0x417400] */
    wr32(0x417424u, (uint32_t)(c->r[0]));  /* 0040d1f7 MOV dword ptr [0x417424],EAX */
    wr32(0x41742cu, (uint32_t)(0x417404u));  /* 0040d1fc MOV dword ptr [0x41742c],0x417404 */
    c->r[0] = 0x417420u;  /* 0040d206 MOV EAX,0x417420 */
    {   /* 0040d20b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d20c LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d20d RET */
}
void fn_0040d20e(X86 *RECOMP_CTX c) {
    {   /* 0040d20e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040d20f MOV EBP,ESP */
    {   /* 0040d211 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0040d212 MOV EDX,dword ptr [EBP + 0xc] */
    {   /* 0040d215 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d216 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d217 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x6u))) & 0xffffu);  /* 0040d218 MOV AX,word ptr [EDX + 0x6] */
    c->r[7] = 0x7ffu;  /* 0040d21c MOV EDI,0x7ff */
    c->r[1] = c->r[0];  /* 0040d221 MOV ECX,EAX */
    {   /* 0040d223 AND EAX,0x8000 */
        uint32_t r_ = (c->r[0] & 0x8000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = shr32_f(c, c->r[1], 0x4u);  /* 0040d228 SHR ECX,0x4 */
    {   /* 0040d22b AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040d22d MOV dword ptr [EBP + 0xc],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0040d230 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32(c->r[2]);  /* 0040d233 MOV EDX,dword ptr [EDX] */
    c->r[3] = (uint32_t)((uint16_t)c->r[1]);  /* 0040d235 MOVZX EBX,CX */
    c->r[6] = 0x80000000u;  /* 0040d238 MOV ESI,0x80000000 */
    {   /* 0040d23d AND EAX,0xfffff */
        uint32_t r_ = (c->r[0] & 0xfffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d242 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 0040d244 MOV dword ptr [EBP + -0x4],ESI */
    if (c->eflags_zf) { c->eip = 0x40d247u; recomp_jump(c, 0x40d25cu); return; }  /* 0040d247 JE 0x40d25c */
    c->eip = 0x40d247u; recomp_jump(c, 0x40d249u); return;
}
void fn_0040d249(X86 *RECOMP_CTX c) {
    {   /* 0040d249 CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x40d24bu; recomp_jump(c, 0x40d255u); return; }  /* 0040d24b JE 0x40d255 */
    c->eip = 0x40d24bu; recomp_jump(c, 0x40d24du); return;
}
void fn_0040d24d(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0x3c00u);  /* 0040d24d LEA EDI,dword ptr [ECX + 0x3c00] */
    c->eip = 0x40d253u; recomp_jump(c, 0x40d27du); return;  /* 0040d253 JMP 0x40d27d */
}
void fn_0040d255(X86 *RECOMP_CTX c) {
    c->r[7] = 0x7fffu;  /* 0040d255 MOV EDI,0x7fff */
    c->eip = 0x40d25au; recomp_jump(c, 0x40d27du); return;  /* 0040d25a JMP 0x40d27d */
}
void fn_0040d25c(X86 *RECOMP_CTX c) {
    {   /* 0040d25c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d25e CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x40d260u; recomp_jump(c, 0x40d274u); return; }  /* 0040d260 JNE 0x40d274 */
    c->eip = 0x40d260u; recomp_jump(c, 0x40d262u); return;
}
void fn_0040d262(X86 *RECOMP_CTX c) {
    {   /* 0040d262 CMP EDX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x40d264u; recomp_jump(c, 0x40d274u); return; }  /* 0040d264 JNE 0x40d274 */
    c->eip = 0x40d264u; recomp_jump(c, 0x40d266u); return;
}
void fn_0040d266(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040d266 MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0040d269 MOV dword ptr [EAX + 0x4],EBX */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0040d26c MOV dword ptr [EAX],EBX */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[3]));  /* 0040d26e MOV word ptr [EAX + 0x8],BX */
    c->eip = 0x40d272u; recomp_jump(c, 0x40d2bfu); return;  /* 0040d272 JMP 0x40d2bf */
}
void fn_0040d274(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0x3c01u);  /* 0040d274 LEA EDI,dword ptr [ECX + 0x3c01] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0040d27a MOV dword ptr [EBP + -0x4],EBX */
    c->r[1] = c->r[2];  /* 0040d27d MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0040d27f SHR ECX,0x15 */
    c->r[0] = shl32_f(c, c->r[0], 0xbu);  /* 0040d282 SHL EAX,0xb */
    {   /* 0040d285 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040d287 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040d28a OR ECX,dword ptr [EBP + -0x4] */
        uint32_t r_ = (c->r[1] | rd32((c->r[5] + 0xfffffffcu))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0xbu);  /* 0040d28d SHL EDX,0xb */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0040d290 MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0040d293 MOV dword ptr [EAX],EDX */
    {   /* 0040d295 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d297u; recomp_jump(c, 0x40d2b6u); return; }  /* 0040d297 JNE 0x40d2b6 */
    c->eip = 0x40d297u; recomp_jump(c, 0x40d299u); return;
}
void fn_0040d27d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0040d27d MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x15u);  /* 0040d27f SHR ECX,0x15 */
    c->r[0] = shl32_f(c, c->r[0], 0xbu);  /* 0040d282 SHL EAX,0xb */
    {   /* 0040d285 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040d287 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040d28a OR ECX,dword ptr [EBP + -0x4] */
        uint32_t r_ = (c->r[1] | rd32((c->r[5] + 0xfffffffcu))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0xbu);  /* 0040d28d SHL EDX,0xb */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0040d290 MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0040d293 MOV dword ptr [EAX],EDX */
    {   /* 0040d295 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d297u; recomp_jump(c, 0x40d2b6u); return; }  /* 0040d297 JNE 0x40d2b6 */
    c->eip = 0x40d297u; recomp_jump(c, 0x40d299u); return;
}
void fn_0040d295(X86 *RECOMP_CTX c) {
    {   /* 0040d295 TEST ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d297u; recomp_jump(c, 0x40d2b6u); return; }  /* 0040d297 JNE 0x40d2b6 */
    c->eip = 0x40d297u; recomp_jump(c, 0x40d299u); return;
}
void fn_0040d299(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0040d299 MOV EDX,dword ptr [EAX] */
    {   /* 0040d29b ADD ECX,ECX */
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
    c->r[3] = c->r[2];  /* 0040d29d MOV EBX,EDX */
    c->r[3] = shr32_f(c, c->r[3], 0x1fu);  /* 0040d29f SHR EBX,0x1f */
    {   /* 0040d2a2 OR EBX,ECX */
        uint32_t r_ = (c->r[3] | c->r[1]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[2] + c->r[2]);  /* 0040d2a4 LEA ECX,dword ptr [EDX + EDX*0x1] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0040d2a7 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0040d2a9 MOV dword ptr [EAX + 0x4],EBX */
    {   /* 0040d2ac ADD EDI,0xffff */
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
    c->r[1] = c->r[3];  /* 0040d2b2 MOV ECX,EBX */
    c->eip = 0x40d2b4u; recomp_jump(c, 0x40d295u); return;  /* 0040d2b4 JMP 0x40d295 */
}
void fn_0040d2b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0040d2b6 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0040d2b9 OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[1]));  /* 0040d2bb MOV word ptr [EAX + 0x8],CX */
    {   /* 0040d2bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d2c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d2c1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d2c2 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d2c3 RET */
}
void fn_0040d2bf(X86 *RECOMP_CTX c) {
    {   /* 0040d2bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040d2c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d2c1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040d2c2 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d2c3 RET */
}
void fn_0040d331(X86 *RECOMP_CTX c) {
    {   /* 0040d331 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0040d332 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 0040d336 MOV EAX,dword ptr [ESI] */
    {   /* 0040d338 CMP dword ptr [EAX],0xe06d7363 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0xe06d7363u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d33eu; recomp_jump(c, 0x40d354u); return; }  /* 0040d33e JNE 0x40d354 */
    c->eip = 0x40d33eu; recomp_jump(c, 0x40d340u); return;
}
void fn_0040d340(X86 *RECOMP_CTX c) {
    {   /* 0040d340 CMP dword ptr [EAX + 0x10],0x3 */
        uint32_t ad_ = (c->r[0] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d344u; recomp_jump(c, 0x40d354u); return; }  /* 0040d344 JNE 0x40d354 */
    c->eip = 0x40d344u; recomp_jump(c, 0x40d346u); return;
}
void fn_0040d346(X86 *RECOMP_CTX c) {
    {   /* 0040d346 CMP dword ptr [EAX + 0x14],0x19930520 */
        uint32_t ad_ = (c->r[0] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x19930520u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40d34du; recomp_jump(c, 0x40d354u); return; }  /* 0040d34d JNE 0x40d354 */
    c->eip = 0x40d34du; recomp_jump(c, 0x40d34fu); return;
}
void fn_0040d34f(X86 *RECOMP_CTX c) {
    c->eip = 0x40d34fu; recomp_jump(c, 0x408c8cu); return;  /* 0040d34f JMP 0x408c8c */
}
void fn_0040d354(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417430u);  /* 0040d354 MOV EAX,dword ptr [0x417430] */
    {   /* 0040d359 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d35bu; recomp_jump(c, 0x40d371u); return; }  /* 0040d35b JE 0x40d371 */
    c->eip = 0x40d35bu; recomp_jump(c, 0x40d35du); return;
}
void fn_0040d35d(X86 *RECOMP_CTX c) {
    {   /* 0040d35d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d35e CALL 0x40d3cd */
        c->r[4] -= 4; wr32(c->r[4], 0x40d363u);
        recomp_call(c, 0x40d3cdu);
        if (c->eip != 0x40d363u) return;
    }
    c->eip = 0x40d35eu; recomp_jump(c, 0x40d363u); return;
}
void fn_0040d363(X86 *RECOMP_CTX c) {
    {   /* 0040d363 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d365 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40d366u; recomp_jump(c, 0x40d371u); return; }  /* 0040d366 JE 0x40d371 */
    c->eip = 0x40d366u; recomp_jump(c, 0x40d368u); return;
}
void fn_0040d368(X86 *RECOMP_CTX c) {
    {   /* 0040d368 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d369 CALL dword ptr [0x417430] */
        uint32_t t_ = rd32(0x417430u);
        c->r[4] -= 4; wr32(c->r[4], 0x40d36fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40d36fu) return;
    }
    c->eip = 0x40d369u; recomp_jump(c, 0x40d36fu); return;
}
void fn_0040d36f(X86 *RECOMP_CTX c) {
    c->eip = 0x40d36fu; recomp_jump(c, 0x40d373u); return;  /* 0040d36f JMP 0x40d373 */
}
void fn_0040d371(X86 *RECOMP_CTX c) {
    {   /* 0040d371 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040d373 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0040d374 RET 0x4 */
}
void fn_0040d373(X86 *RECOMP_CTX c) {
    {   /* 0040d373 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0040d374 RET 0x4 */
}
void fn_0040d395(X86 *RECOMP_CTX c) {
    {   /* 0040d395 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d396 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d398 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d399 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d39d PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3a1 CALL dword ptr [0x4110c8] */
        uint32_t t_ = rd32(0x4110c8u);
        c->r[4] -= 4; wr32(c->r[4], 0x40d3a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40d3a7u) return;
    }
    c->eip = 0x40d3a1u; recomp_jump(c, 0x40d3a7u); return;
}
void fn_0040d3a7(X86 *RECOMP_CTX c) {
    {   /* 0040d3a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d3a9u; recomp_jump(c, 0x40d3adu); return; }  /* 0040d3a9 JE 0x40d3ad */
    c->eip = 0x40d3a9u; recomp_jump(c, 0x40d3abu); return;
}
void fn_0040d3ab(X86 *RECOMP_CTX c) {
    {   /* 0040d3ab XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0040d3ad MOV EAX,ESI */
    {   /* 0040d3af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3b0 RET */
}
void fn_0040d3ad(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040d3ad MOV EAX,ESI */
    {   /* 0040d3af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3b0 RET */
}
void fn_0040d3b1(X86 *RECOMP_CTX c) {
    {   /* 0040d3b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d3b5 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3b9 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3bd CALL dword ptr [0x411100] */
        uint32_t t_ = rd32(0x411100u);
        c->r[4] -= 4; wr32(c->r[4], 0x40d3c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40d3c3u) return;
    }
    c->eip = 0x40d3bdu; recomp_jump(c, 0x40d3c3u); return;
}
void fn_0040d3c3(X86 *RECOMP_CTX c) {
    {   /* 0040d3c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d3c5u; recomp_jump(c, 0x40d3c9u); return; }  /* 0040d3c5 JE 0x40d3c9 */
    c->eip = 0x40d3c5u; recomp_jump(c, 0x40d3c7u); return;
}
void fn_0040d3c7(X86 *RECOMP_CTX c) {
    {   /* 0040d3c7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0040d3c9 MOV EAX,ESI */
    {   /* 0040d3cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3cc RET */
}
void fn_0040d3c9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040d3c9 MOV EAX,ESI */
    {   /* 0040d3cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3cc RET */
}
void fn_0040d3cd(X86 *RECOMP_CTX c) {
    {   /* 0040d3cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3ce PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3d0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040d3d1 PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3d5 CALL dword ptr [0x4110c4] */
        uint32_t t_ = rd32(0x4110c4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40d3dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40d3dbu) return;
    }
    c->eip = 0x40d3d5u; recomp_jump(c, 0x40d3dbu); return;
}
void fn_0040d3db(X86 *RECOMP_CTX c) {
    {   /* 0040d3db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40d3ddu; recomp_jump(c, 0x40d3e1u); return; }  /* 0040d3dd JE 0x40d3e1 */
    c->eip = 0x40d3ddu; recomp_jump(c, 0x40d3dfu); return;
}
void fn_0040d3df(X86 *RECOMP_CTX c) {
    {   /* 0040d3df XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0040d3e1 MOV EAX,ESI */
    {   /* 0040d3e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3e4 RET */
}
void fn_0040d3e1(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040d3e1 MOV EAX,ESI */
    {   /* 0040d3e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040d3e4 RET */
}
void fn_0040d3e5(X86 *RECOMP_CTX c) {
    {   /* 0040d3e5 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3e7 CALL 0x40c6f5 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d3ecu);
        recomp_call(c, 0x40c6f5u);
        if (c->eip != 0x40d3ecu) return;
    }
    c->eip = 0x40d3e7u; recomp_jump(c, 0x40d3ecu); return;
}
void fn_0040d3ec(X86 *RECOMP_CTX c) {
    {   /* 0040d3ec PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3ee CALL 0x40f089 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d3f3u);
        recomp_call(c, 0x40f089u);
        if (c->eip != 0x40d3f3u) return;
    }
    c->eip = 0x40d3eeu; recomp_jump(c, 0x40d3f3u); return;
}
void fn_0040d3f3(X86 *RECOMP_CTX c) {
    {   /* 0040d3f3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d3f4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040d3f5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040d3f7 CALL 0x407086 */
        c->r[4] -= 4; wr32(c->r[4], 0x40d3fcu);
        recomp_call(c, 0x407086u);
        if (c->eip != 0x40d3fcu) return;
    }
    c->eip = 0x40d3f7u; recomp_jump(c, 0x40d3fcu); return;
}
void fn_0040e784(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0040e784 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0040e788 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0040e789 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0040e78d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[2] + c->r[6]);  /* 0040e78f LEA ECX,dword ptr [EDX + ESI*0x1] */
    {   /* 0040e792 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40e794u; recomp_jump(c, 0x40e79au); return; }  /* 0040e794 JB 0x40e79a */
    c->eip = 0x40e794u; recomp_jump(c, 0x40e796u); return;
}
void fn_0040e796(X86 *RECOMP_CTX c) {
    {   /* 0040e796 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40e798u; recomp_jump(c, 0x40e79du); return; }  /* 0040e798 JAE 0x40e79d */
    c->eip = 0x40e798u; recomp_jump(c, 0x40e79au); return;
}
void fn_0040e79a(X86 *RECOMP_CTX c) {
    {   /* 0040e79a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e79c POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0040e79d MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0040e7a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0040e7a2 MOV dword ptr [EDX],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e7a4 RET */
}
void fn_0040e79d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0040e79d MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0040e7a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0040e7a2 MOV dword ptr [EDX],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e7a4 RET */
}
void fn_0040e7a5(X86 *RECOMP_CTX c) {
    {   /* 0040e7a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0040e7a6 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0040e7aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0040e7ab MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0040e7af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7b0 PUSH dword ptr [EDI] */
        uint32_t v_ = rd32(c->r[7]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7b2 PUSH dword ptr [ESI] */
        uint32_t v_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7b4 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7b9u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7b9u) return;
    }
    c->eip = 0x40e7b4u; recomp_jump(c, 0x40e7b9u); return;
}
void fn_0040e7b9(X86 *RECOMP_CTX c) {
    {   /* 0040e7b9 ADD ESP,0xc */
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
    {   /* 0040e7bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e7beu; recomp_jump(c, 0x40e7d7u); return; }  /* 0040e7be JE 0x40e7d7 */
    c->eip = 0x40e7beu; recomp_jump(c, 0x40e7c0u); return;
}
void fn_0040e7c0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0040e7c0 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0040e7c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7c6 PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7c8 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7cdu);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7cdu) return;
    }
    c->eip = 0x40e7c8u; recomp_jump(c, 0x40e7cdu); return;
}
void fn_0040e7cd(X86 *RECOMP_CTX c) {
    {   /* 0040e7cd ADD ESP,0xc */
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
    {   /* 0040e7d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e7d2u; recomp_jump(c, 0x40e7d7u); return; }  /* 0040e7d2 JE 0x40e7d7 */
    c->eip = 0x40e7d2u; recomp_jump(c, 0x40e7d4u); return;
}
void fn_0040e7d4(X86 *RECOMP_CTX c) {
    {   /* 0040e7d4 INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    c->r[0] = (c->r[6] + 0x4u);  /* 0040e7d7 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0040e7da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7db PUSH dword ptr [EDI + 0x4] */
        uint32_t v_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7de PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7e0 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7e5u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7e5u) return;
    }
    c->eip = 0x40e7e0u; recomp_jump(c, 0x40e7e5u); return;
}
void fn_0040e7d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0040e7d7 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0040e7da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7db PUSH dword ptr [EDI + 0x4] */
        uint32_t v_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7de PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7e0 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7e5u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7e5u) return;
    }
    c->eip = 0x40e7e0u; recomp_jump(c, 0x40e7e5u); return;
}
void fn_0040e7e5(X86 *RECOMP_CTX c) {
    {   /* 0040e7e5 ADD ESP,0xc */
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
    {   /* 0040e7e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e7eau; recomp_jump(c, 0x40e7efu); return; }  /* 0040e7ea JE 0x40e7ef */
    c->eip = 0x40e7eau; recomp_jump(c, 0x40e7ecu); return;
}
void fn_0040e7ec(X86 *RECOMP_CTX c) {
    {   /* 0040e7ec INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    c->r[0] = (c->r[6] + 0x8u);  /* 0040e7ef LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0040e7f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f3 PUSH dword ptr [EDI + 0x8] */
        uint32_t v_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f6 PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f8 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7fdu);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7fdu) return;
    }
    c->eip = 0x40e7f8u; recomp_jump(c, 0x40e7fdu); return;
}
void fn_0040e7ef(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 0040e7ef LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0040e7f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f3 PUSH dword ptr [EDI + 0x8] */
        uint32_t v_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f6 PUSH dword ptr [EAX] */
        uint32_t v_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e7f8 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e7fdu);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40e7fdu) return;
    }
    c->eip = 0x40e7f8u; recomp_jump(c, 0x40e7fdu); return;
}
void fn_0040e7fd(X86 *RECOMP_CTX c) {
    {   /* 0040e7fd ADD ESP,0xc */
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
    {   /* 0040e800 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040e801 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e802 RET */
}
void fn_0040e803(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040e803 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040e807 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e808 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0040e809 MOV ESI,dword ptr [EAX] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 0040e80b MOV EDI,dword ptr [EAX + 0x4] */
    c->r[1] = c->r[6];  /* 0040e80e MOV ECX,ESI */
    {   /* 0040e810 ADD ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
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
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0040e812 MOV dword ptr [EAX],ESI */
    c->r[6] = (c->r[7] + c->r[7]);  /* 0040e814 LEA ESI,dword ptr [EDI + EDI*0x1] */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0040e817 SHR ECX,0x1f */
    {   /* 0040e81a OR ESI,ECX */
        uint32_t r_ = (c->r[6] | c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0040e81c MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[7];  /* 0040e81f MOV EDX,EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0040e821 MOV dword ptr [EAX + 0x4],ESI */
    c->r[2] = shr32_f(c, c->r[2], 0x1fu);  /* 0040e824 SHR EDX,0x1f */
    c->r[1] = shl32_f(c, c->r[1], 0x1u);  /* 0040e827 SHL ECX,0x1 */
    {   /* 0040e829 OR ECX,EDX */
        uint32_t r_ = (c->r[1] | c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e82b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0040e82c MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0040e82f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e830 RET */
}
void fn_0040e831(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040e831 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040e835 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e836 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0040e837 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0040e83a MOV ECX,dword ptr [EAX + 0x4] */
    c->r[6] = c->r[2];  /* 0040e83d MOV ESI,EDX */
    c->r[7] = c->r[1];  /* 0040e83f MOV EDI,ECX */
    c->r[6] = shl32_f(c, c->r[6], 0x1fu);  /* 0040e841 SHL ESI,0x1f */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0040e844 SHR ECX,0x1 */
    {   /* 0040e846 OR ECX,ESI */
        uint32_t r_ = (c->r[1] | c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0040e848 MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32(c->r[0]);  /* 0040e84b MOV ECX,dword ptr [EAX] */
    c->r[7] = shl32_f(c, c->r[7], 0x1fu);  /* 0040e84d SHL EDI,0x1f */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0040e850 SHR ECX,0x1 */
    c->r[2] = shr32_f(c, c->r[2], 0x1u);  /* 0040e852 SHR EDX,0x1 */
    {   /* 0040e854 OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e856 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0040e857 MOV dword ptr [EAX + 0x8],EDX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0040e85a MOV dword ptr [EAX],ECX */
    {   /* 0040e85c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e85d RET */
}
void fn_0040e85e(X86 *RECOMP_CTX c) {
    {   /* 0040e85e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040e85f MOV EBP,ESP */
    {   /* 0040e861 SUB ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040e864 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040e867 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 0040e868 MOV EBX,dword ptr [EBP + 0x10] */
    {   /* 0040e86b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e86d CMP EAX,EDX */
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
    {   /* 0040e86f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x404eu));  /* 0040e870 MOV dword ptr [EBP + -0x4],0x404e */
    wr32(c->r[3], (uint32_t)(c->r[2]));  /* 0040e877 MOV dword ptr [EBX],EDX */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[2]));  /* 0040e879 MOV dword ptr [EBX + 0x4],EDX */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0040e87c MOV dword ptr [EBX + 0x8],EDX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40e87fu; recomp_jump(c, 0x40e8d2u); return; }  /* 0040e87f JBE 0x40e8d2 */
    c->eip = 0x40e87fu; recomp_jump(c, 0x40e881u); return;
}
void fn_0040e881(X86 *RECOMP_CTX c) {
    {   /* 0040e881 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0040e882 MOV dword ptr [EBP + 0x10],EAX */
    c->r[6] = c->r[3];  /* 0040e885 MOV ESI,EBX */
    c->r[7] = (c->r[5] + 0xfffffff0u);  /* 0040e887 LEA EDI,dword ptr [EBP + -0x10] */
    movsd(c);  /* 0040e88a MOVSD */
    movsd(c);  /* 0040e88b MOVSD */
    {   /* 0040e88c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 0040e88d MOVSD */
    {   /* 0040e88e CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e893u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40e893u) return;
    }
    c->eip = 0x40e88eu; recomp_jump(c, 0x40e893u); return;
}
void fn_0040e885(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[3];  /* 0040e885 MOV ESI,EBX */
    c->r[7] = (c->r[5] + 0xfffffff0u);  /* 0040e887 LEA EDI,dword ptr [EBP + -0x10] */
    movsd(c);  /* 0040e88a MOVSD */
    movsd(c);  /* 0040e88b MOVSD */
    {   /* 0040e88c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 0040e88d MOVSD */
    {   /* 0040e88e CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e893u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40e893u) return;
    }
    c->eip = 0x40e88eu; recomp_jump(c, 0x40e893u); return;
}
void fn_0040e893(X86 *RECOMP_CTX c) {
    {   /* 0040e893 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e894 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e899u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40e899u) return;
    }
    c->eip = 0x40e894u; recomp_jump(c, 0x40e899u); return;
}
void fn_0040e899(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040e899 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040e89c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e89d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e89e CALL 0x40e7a5 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e8a3u);
        recomp_call(c, 0x40e7a5u);
        if (c->eip != 0x40e8a3u) return;
    }
    c->eip = 0x40e89eu; recomp_jump(c, 0x40e8a3u); return;
}
void fn_0040e8a3(X86 *RECOMP_CTX c) {
    {   /* 0040e8a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e8a4 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e8a9u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40e8a9u) return;
    }
    c->eip = 0x40e8a4u; recomp_jump(c, 0x40e8a9u); return;
}
void fn_0040e8a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040e8a9 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040e8ac AND dword ptr [EBP + -0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e8b0 AND dword ptr [EBP + -0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[0]));  /* 0040e8b4 MOVSX EAX,byte ptr [EAX] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 0040e8b7 MOV dword ptr [EBP + -0x10],EAX */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040e8ba LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040e8bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e8be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e8bf CALL 0x40e7a5 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e8c4u);
        recomp_call(c, 0x40e7a5u);
        if (c->eip != 0x40e8c4u) return;
    }
    c->eip = 0x40e8bfu; recomp_jump(c, 0x40e8c4u); return;
}
void fn_0040e8c4(X86 *RECOMP_CTX c) {
    {   /* 0040e8c4 ADD ESP,0x1c */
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
    {   /* 0040e8c7 INC dword ptr [EBP + 0x8] */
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
    {   /* 0040e8ca DEC dword ptr [EBP + 0x10] */
        uint32_t ad_ = (c->r[5] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x40e8cdu; recomp_jump(c, 0x40e885u); return; }  /* 0040e8cd JNE 0x40e885 */
    c->eip = 0x40e8cdu; recomp_jump(c, 0x40e8cfu); return;
}
void fn_0040e8cf(X86 *RECOMP_CTX c) {
    {   /* 0040e8cf XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e8d1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040e8d2 CMP dword ptr [EBX + 0x8],EDX */
        uint32_t ad_ = (c->r[3] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e8d5u; recomp_jump(c, 0x40e8ffu); return; }  /* 0040e8d5 JNE 0x40e8ff */
    c->eip = 0x40e8d5u; recomp_jump(c, 0x40e8d7u); return;
}
void fn_0040e8d2(X86 *RECOMP_CTX c) {
    {   /* 0040e8d2 CMP dword ptr [EBX + 0x8],EDX */
        uint32_t ad_ = (c->r[3] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e8d5u; recomp_jump(c, 0x40e8ffu); return; }  /* 0040e8d5 JNE 0x40e8ff */
    c->eip = 0x40e8d5u; recomp_jump(c, 0x40e8d7u); return;
}
void fn_0040e8d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0040e8d7 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[0] = c->r[1];  /* 0040e8da MOV EAX,ECX */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 0040e8dc SHR EAX,0x10 */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0040e8df MOV dword ptr [EBX + 0x8],EAX */
    c->r[0] = rd32(c->r[3]);  /* 0040e8e2 MOV EAX,dword ptr [EBX] */
    c->r[6] = c->r[0];  /* 0040e8e4 MOV ESI,EAX */
    c->r[6] = shr32_f(c, c->r[6], 0x10u);  /* 0040e8e6 SHR ESI,0x10 */
    c->r[1] = shl32_f(c, c->r[1], 0x10u);  /* 0040e8e9 SHL ECX,0x10 */
    {   /* 0040e8ec OR ESI,ECX */
        uint32_t r_ = (c->r[6] | c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0040e8ee SHL EAX,0x10 */
    {   /* 0040e8f1 ADD dword ptr [EBP + -0x4],0xfff0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0xfff0u;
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
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[6]));  /* 0040e8f8 MOV dword ptr [EBX + 0x4],ESI */
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0040e8fb MOV dword ptr [EBX],EAX */
    c->eip = 0x40e8fdu; recomp_jump(c, 0x40e8d2u); return;  /* 0040e8fd JMP 0x40e8d2 */
}
void fn_0040e8ff(X86 *RECOMP_CTX c) {
    c->r[6] = 0x8000u;  /* 0040e8ff MOV ESI,0x8000 */
    {   /* 0040e904 TEST dword ptr [EBX + 0x8],ESI */
        uint32_t r_ = (rd32((c->r[3] + 0x8u)) & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e907u; recomp_jump(c, 0x40e919u); return; }  /* 0040e907 JNE 0x40e919 */
    c->eip = 0x40e907u; recomp_jump(c, 0x40e909u); return;
}
void fn_0040e904(X86 *RECOMP_CTX c) {
    {   /* 0040e904 TEST dword ptr [EBX + 0x8],ESI */
        uint32_t r_ = (rd32((c->r[3] + 0x8u)) & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e907u; recomp_jump(c, 0x40e919u); return; }  /* 0040e907 JNE 0x40e919 */
    c->eip = 0x40e907u; recomp_jump(c, 0x40e909u); return;
}
void fn_0040e909(X86 *RECOMP_CTX c) {
    {   /* 0040e909 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e90a CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40e90fu);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40e90fu) return;
    }
    c->eip = 0x40e90au; recomp_jump(c, 0x40e90fu); return;
}
void fn_0040e90f(X86 *RECOMP_CTX c) {
    {   /* 0040e90f ADD dword ptr [EBP + -0x4],0xffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0xffffu;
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
    {   /* 0040e916 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40e917u; recomp_jump(c, 0x40e904u); return;  /* 0040e917 JMP 0x40e904 */
}
void fn_0040e919(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[5] + 0xfffffffcu))) & 0xffffu);  /* 0040e919 MOV AX,word ptr [EBP + -0x4] */
    {   /* 0040e91d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr16((c->r[3] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0040e91e MOV word ptr [EBX + 0xa],AX */
    {   /* 0040e922 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040e923 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e924 RET */
}
void fn_0040e925(X86 *RECOMP_CTX c) {
    {   /* 0040e925 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040e926 MOV EBP,ESP */
    {   /* 0040e928 SUB ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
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
    {   /* 0040e92b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e92c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e92d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0040e92e MOV EDI,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[5] + 0xffffffa4u);  /* 0040e931 LEA EAX,dword ptr [EBP + -0x5c] */
    {   /* 0040e934 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 0040e936 MOV dword ptr [EBP + -0xc],EAX */
    {   /* 0040e939 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e93b POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[0]));  /* 0040e93c MOV dword ptr [EBP + -0x28],EAX */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[2]));  /* 0040e93f MOV dword ptr [EBP + -0x18],EDX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040e942 MOV dword ptr [EBP + -0x4],EAX */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 0040e945 MOV dword ptr [EBP + -0x10],EAX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 0040e948 MOV dword ptr [EBP + -0x24],EAX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 0040e94b MOV dword ptr [EBP + -0x20],EAX */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 0040e94e MOV dword ptr [EBP + -0x2c],EAX */
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[0]));  /* 0040e951 MOV dword ptr [EBP + -0x30],EAX */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0040e954 MOV dword ptr [EBP + -0x1c],EAX */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 0040e957 MOV dword ptr [EBP + -0x8],EAX */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 0040e95a MOV dword ptr [EBP + -0x14],EAX */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[7]));  /* 0040e95d MOV dword ptr [EBP + 0x10],EDI */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040e960 MOV CL,byte ptr [EDI] */
    {   /* 0040e962 CMP CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e965u; recomp_jump(c, 0x40e976u); return; }  /* 0040e965 JE 0x40e976 */
    c->eip = 0x40e965u; recomp_jump(c, 0x40e967u); return;
}
void fn_0040e960(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040e960 MOV CL,byte ptr [EDI] */
    {   /* 0040e962 CMP CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e965u; recomp_jump(c, 0x40e976u); return; }  /* 0040e965 JE 0x40e976 */
    c->eip = 0x40e965u; recomp_jump(c, 0x40e967u); return;
}
void fn_0040e967(X86 *RECOMP_CTX c) {
    {   /* 0040e967 CMP CL,0x9 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e96au; recomp_jump(c, 0x40e976u); return; }  /* 0040e96a JE 0x40e976 */
    c->eip = 0x40e96au; recomp_jump(c, 0x40e96cu); return;
}
void fn_0040e96c(X86 *RECOMP_CTX c) {
    {   /* 0040e96c CMP CL,0xa */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e96fu; recomp_jump(c, 0x40e976u); return; }  /* 0040e96f JE 0x40e976 */
    c->eip = 0x40e96fu; recomp_jump(c, 0x40e971u); return;
}
void fn_0040e971(X86 *RECOMP_CTX c) {
    {   /* 0040e971 CMP CL,0xd */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e974u; recomp_jump(c, 0x40e979u); return; }  /* 0040e974 JNE 0x40e979 */
    c->eip = 0x40e974u; recomp_jump(c, 0x40e976u); return;
}
void fn_0040e976(X86 *RECOMP_CTX c) {
    {   /* 0040e976 INC EDI */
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
    c->eip = 0x40e977u; recomp_jump(c, 0x40e960u); return;  /* 0040e977 JMP 0x40e960 */
}
void fn_0040e979(X86 *RECOMP_CTX c) {
    {   /* 0040e979 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e97b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040e97c MOV BL,byte ptr [EDI] */
    {   /* 0040e97e INC EDI */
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
    {   /* 0040e97f CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40e982u; recomp_jump(c, 0x40ebffu); return; }  /* 0040e982 JA 0x40ebff */
    c->eip = 0x40e982u; recomp_jump(c, 0x40e988u); return;
}
void fn_0040e97c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040e97c MOV BL,byte ptr [EDI] */
    {   /* 0040e97e INC EDI */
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
    {   /* 0040e97f CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40e982u; recomp_jump(c, 0x40ebffu); return; }  /* 0040e982 JA 0x40ebff */
    c->eip = 0x40e982u; recomp_jump(c, 0x40e988u); return;
}
void fn_0040e988(X86 *RECOMP_CTX c) {
    {   /* 0040e988 JMP dword ptr [EAX*0x4 + 0x40edc6] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x40edc6u));
        switch (t_) {
        case 0x40e98fu: TAIL_FN(0040e98f); return;
        case 0x40e9deu: TAIL_FN(0040e9de); return;
        case 0x40ea35u: TAIL_FN(0040ea35); return;
        case 0x40ea5fu: TAIL_FN(0040ea5f); return;
        case 0x40eabau: TAIL_FN(0040eaba); return;
        case 0x40eb31u: TAIL_FN(0040eb31); return;
        case 0x40eb67u: TAIL_FN(0040eb67); return;
        case 0x40eb90u: TAIL_FN(0040eb90); return;
        case 0x40ebb1u: TAIL_FN(0040ebb1); return;
        case 0x40ebcbu: TAIL_FN(0040ebcb); return;
        case 0x40ebffu: TAIL_FN(0040ebff); return;
        case 0x40ec15u: TAIL_FN(0040ec15); return;
        default: c->eip = 0x40e988u; recomp_jump(c, t_); return;
        }
    }
}
void fn_0040e98f(X86 *RECOMP_CTX c) {
    {   /* 0040e98f CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40e992u; recomp_jump(c, 0x40e9a0u); return; }  /* 0040e992 JL 0x40e9a0 */
    c->eip = 0x40e992u; recomp_jump(c, 0x40e994u); return;
}
void fn_0040e994(X86 *RECOMP_CTX c) {
    {   /* 0040e994 CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40e997u; recomp_jump(c, 0x40e9a0u); return; }  /* 0040e997 JG 0x40e9a0 */
    c->eip = 0x40e997u; recomp_jump(c, 0x40e999u); return;
}
void fn_0040e999(X86 *RECOMP_CTX c) {
    {   /* 0040e999 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40e99bu; recomp_jump(c, 0x40ebbdu); return;  /* 0040e99b JMP 0x40ebbd */
}
void fn_0040e9a0(X86 *RECOMP_CTX c) {
    {   /* 0040e9a0 CMP BL,byte ptr [0x4148e8] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8(0x4148e8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e9a6u; recomp_jump(c, 0x40e9afu); return; }  /* 0040e9a6 JNE 0x40e9af */
    c->eip = 0x40e9a6u; recomp_jump(c, 0x40e9a8u); return;
}
void fn_0040e9a8(X86 *RECOMP_CTX c) {
    {   /* 0040e9a8 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40e9aau; recomp_jump(c, 0x40ebf5u); return;  /* 0040e9aa JMP 0x40ebf5 */
}
void fn_0040e9af(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0040e9af MOVSX EAX,BL */
    {   /* 0040e9b2 SUB EAX,0x2b */
        uint32_t a_ = c->r[0], b_ = 0x2bu;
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
    if (c->eflags_zf) { c->eip = 0x40e9b5u; recomp_jump(c, 0x40e9d5u); return; }  /* 0040e9b5 JE 0x40e9d5 */
    c->eip = 0x40e9b5u; recomp_jump(c, 0x40e9b7u); return;
}
void fn_0040e9b7(X86 *RECOMP_CTX c) {
    {   /* 0040e9b7 DEC EAX */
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
    {   /* 0040e9b8 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x40e9b9u; recomp_jump(c, 0x40e9c9u); return; }  /* 0040e9b9 JE 0x40e9c9 */
    c->eip = 0x40e9b9u; recomp_jump(c, 0x40e9bbu); return;
}
void fn_0040e9bb(X86 *RECOMP_CTX c) {
    {   /* 0040e9bb SUB EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    if (!c->eflags_zf) { c->eip = 0x40e9beu; recomp_jump(c, 0x40ec98u); return; }  /* 0040e9be JNE 0x40ec98 */
    c->eip = 0x40e9beu; recomp_jump(c, 0x40e9c4u); return;
}
void fn_0040e9c4(X86 *RECOMP_CTX c) {
    c->eip = 0x40e9c4u; recomp_jump(c, 0x40ea58u); return;  /* 0040e9c4 JMP 0x40ea58 */
}
void fn_0040e9c9(X86 *RECOMP_CTX c) {
    {   /* 0040e9c9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(0x8000u));  /* 0040e9cb MOV dword ptr [EBP + -0x28],0x8000 */
    {   /* 0040e9d2 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40e9d3u; recomp_jump(c, 0x40e97cu); return;  /* 0040e9d3 JMP 0x40e97c */
}
void fn_0040e9d5(X86 *RECOMP_CTX c) {
    {   /* 0040e9d5 AND dword ptr [EBP + -0x28],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e9d9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e9db POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40e9dcu; recomp_jump(c, 0x40e97cu); return;  /* 0040e9dc JMP 0x40e97c */
}
void fn_0040e9de(X86 *RECOMP_CTX c) {
    {   /* 0040e9de CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[2]));  /* 0040e9e1 MOV dword ptr [EBP + -0x10],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40e9e4u; recomp_jump(c, 0x40e9ebu); return; }  /* 0040e9e4 JL 0x40e9eb */
    c->eip = 0x40e9e4u; recomp_jump(c, 0x40e9e6u); return;
}
void fn_0040e9e6(X86 *RECOMP_CTX c) {
    {   /* 0040e9e6 CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40e9e9u; recomp_jump(c, 0x40e999u); return; }  /* 0040e9e9 JLE 0x40e999 */
    c->eip = 0x40e9e9u; recomp_jump(c, 0x40e9ebu); return;
}
void fn_0040e9eb(X86 *RECOMP_CTX c) {
    {   /* 0040e9eb CMP BL,byte ptr [0x4148e8] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8(0x4148e8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e9f1u; recomp_jump(c, 0x40eab3u); return; }  /* 0040e9f1 JE 0x40eab3 */
    c->eip = 0x40e9f1u; recomp_jump(c, 0x40e9f7u); return;
}
void fn_0040e9f7(X86 *RECOMP_CTX c) {
    {   /* 0040e9f7 CMP BL,0x2b */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e9fau; recomp_jump(c, 0x40ea2du); return; }  /* 0040e9fa JE 0x40ea2d */
    c->eip = 0x40e9fau; recomp_jump(c, 0x40e9fcu); return;
}
void fn_0040e9fc(X86 *RECOMP_CTX c) {
    {   /* 0040e9fc CMP BL,0x2d */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e9ffu; recomp_jump(c, 0x40ea2du); return; }  /* 0040e9ff JE 0x40ea2d */
    c->eip = 0x40e9ffu; recomp_jump(c, 0x40ea01u); return;
}
void fn_0040ea01(X86 *RECOMP_CTX c) {
    {   /* 0040ea01 CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ea04u; recomp_jump(c, 0x40ea58u); return; }  /* 0040ea04 JE 0x40ea58 */
    c->eip = 0x40ea04u; recomp_jump(c, 0x40ea06u); return;
}
void fn_0040ea06(X86 *RECOMP_CTX c) {
    {   /* 0040ea06 CMP BL,0x43 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea09u; recomp_jump(c, 0x40ec98u); return; }  /* 0040ea09 JLE 0x40ec98 */
    c->eip = 0x40ea09u; recomp_jump(c, 0x40ea0fu); return;
}
void fn_0040ea0f(X86 *RECOMP_CTX c) {
    {   /* 0040ea0f CMP BL,0x45 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x45u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea12u; recomp_jump(c, 0x40ea26u); return; }  /* 0040ea12 JLE 0x40ea26 */
    c->eip = 0x40ea12u; recomp_jump(c, 0x40ea14u); return;
}
void fn_0040ea14(X86 *RECOMP_CTX c) {
    {   /* 0040ea14 CMP BL,0x63 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x63u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea17u; recomp_jump(c, 0x40ec98u); return; }  /* 0040ea17 JLE 0x40ec98 */
    c->eip = 0x40ea17u; recomp_jump(c, 0x40ea1du); return;
}
void fn_0040ea1d(X86 *RECOMP_CTX c) {
    {   /* 0040ea1d CMP BL,0x65 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x65u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40ea20u; recomp_jump(c, 0x40ec98u); return; }  /* 0040ea20 JG 0x40ec98 */
    c->eip = 0x40ea20u; recomp_jump(c, 0x40ea26u); return;
}
void fn_0040ea26(X86 *RECOMP_CTX c) {
    {   /* 0040ea26 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40ea28u; recomp_jump(c, 0x40ebf5u); return;  /* 0040ea28 JMP 0x40ebf5 */
}
void fn_0040ea2d(X86 *RECOMP_CTX c) {
    {   /* 0040ea2d DEC EDI */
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
    {   /* 0040ea2e PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40ea30u; recomp_jump(c, 0x40ebf5u); return;  /* 0040ea30 JMP 0x40ebf5 */
}
void fn_0040ea35(X86 *RECOMP_CTX c) {
    {   /* 0040ea35 CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40ea38u; recomp_jump(c, 0x40ea43u); return; }  /* 0040ea38 JL 0x40ea43 */
    c->eip = 0x40ea38u; recomp_jump(c, 0x40ea3au); return;
}
void fn_0040ea3a(X86 *RECOMP_CTX c) {
    {   /* 0040ea3a CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea3du; recomp_jump(c, 0x40e999u); return; }  /* 0040ea3d JLE 0x40e999 */
    c->eip = 0x40ea3du; recomp_jump(c, 0x40ea43u); return;
}
void fn_0040ea43(X86 *RECOMP_CTX c) {
    {   /* 0040ea43 CMP BL,byte ptr [0x4148e8] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8(0x4148e8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ea49u; recomp_jump(c, 0x40e9a8u); return; }  /* 0040ea49 JE 0x40e9a8 */
    c->eip = 0x40ea49u; recomp_jump(c, 0x40ea4fu); return;
}
void fn_0040ea4f(X86 *RECOMP_CTX c) {
    {   /* 0040ea4f CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ea52u; recomp_jump(c, 0x40ec0du); return; }  /* 0040ea52 JNE 0x40ec0d */
    c->eip = 0x40ea52u; recomp_jump(c, 0x40ea58u); return;
}
void fn_0040ea58(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0040ea58 MOV EAX,EDX */
    c->eip = 0x40ea5au; recomp_jump(c, 0x40e97cu); return;  /* 0040ea5a JMP 0x40e97c */
}
void fn_0040ea5f(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[2]));  /* 0040ea5f MOV dword ptr [EBP + -0x10],EDX */
    {   /* 0040ea62 CMP dword ptr [0x4148e4],EDX */
        uint32_t ad_ = 0x4148e4u;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea68u; recomp_jump(c, 0x40ea7bu); return; }  /* 0040ea68 JLE 0x40ea7b */
    c->eip = 0x40ea68u; recomp_jump(c, 0x40ea6au); return;
}
void fn_0040ea62(X86 *RECOMP_CTX c) {
    {   /* 0040ea62 CMP dword ptr [0x4148e4],EDX */
        uint32_t ad_ = 0x4148e4u;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ea68u; recomp_jump(c, 0x40ea7bu); return; }  /* 0040ea68 JLE 0x40ea7b */
    c->eip = 0x40ea68u; recomp_jump(c, 0x40ea6au); return;
}
void fn_0040ea6a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ea6a MOVZX EAX,BL */
    {   /* 0040ea6d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ea6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ea6f CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ea74u);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40ea74u) return;
    }
    c->eip = 0x40ea6fu; recomp_jump(c, 0x40ea74u); return;
}
void fn_0040ea74(X86 *RECOMP_CTX c) {
    {   /* 0040ea74 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ea75 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ea76 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ea78 POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    c->eip = 0x40ea79u; recomp_jump(c, 0x40ea89u); return;  /* 0040ea79 JMP 0x40ea89 */
}
void fn_0040ea7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4146d8u);  /* 0040ea7b MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ea81 MOVZX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040ea84 MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040ea87 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ea89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ea8bu; recomp_jump(c, 0x40eaabu); return; }  /* 0040ea8b JE 0x40eaab */
    c->eip = 0x40ea8bu; recomp_jump(c, 0x40ea8du); return;
}
void fn_0040ea89(X86 *RECOMP_CTX c) {
    {   /* 0040ea89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ea8bu; recomp_jump(c, 0x40eaabu); return; }  /* 0040ea8b JE 0x40eaab */
    c->eip = 0x40ea8bu; recomp_jump(c, 0x40ea8du); return;
}
void fn_0040ea8d(X86 *RECOMP_CTX c) {
    {   /* 0040ea8d CMP dword ptr [EBP + -0x4],0x19 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0x19u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40ea91u; recomp_jump(c, 0x40eaa3u); return; }  /* 0040ea91 JAE 0x40eaa3 */
    c->eip = 0x40ea91u; recomp_jump(c, 0x40ea93u); return;
}
void fn_0040ea93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 0040ea93 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0040ea96 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 0040ea99 SUB BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ea9c INC dword ptr [EBP + -0xc] */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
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
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0040ea9f MOV byte ptr [EAX],BL */
    c->eip = 0x40eaa1u; recomp_jump(c, 0x40eaa6u); return;  /* 0040eaa1 JMP 0x40eaa6 */
}
void fn_0040eaa3(X86 *RECOMP_CTX c) {
    {   /* 0040eaa3 INC dword ptr [EBP + -0x8] */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eaa6 MOV BL,byte ptr [EDI] */
    {   /* 0040eaa8 INC EDI */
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
    c->eip = 0x40eaa9u; recomp_jump(c, 0x40ea62u); return;  /* 0040eaa9 JMP 0x40ea62 */
}
void fn_0040eaa6(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eaa6 MOV BL,byte ptr [EDI] */
    {   /* 0040eaa8 INC EDI */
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
    c->eip = 0x40eaa9u; recomp_jump(c, 0x40ea62u); return;  /* 0040eaa9 JMP 0x40ea62 */
}
void fn_0040eaab(X86 *RECOMP_CTX c) {
    {   /* 0040eaab CMP BL,byte ptr [0x4148e8] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8(0x4148e8u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40eab1u; recomp_jump(c, 0x40eb1au); return; }  /* 0040eab1 JNE 0x40eb1a */
    c->eip = 0x40eab1u; recomp_jump(c, 0x40eab3u); return;
}
void fn_0040eab3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040eab3 MOV EAX,ESI */
    c->eip = 0x40eab5u; recomp_jump(c, 0x40e97cu); return;  /* 0040eab5 JMP 0x40e97c */
}
void fn_0040eaba(X86 *RECOMP_CTX c) {
    {   /* 0040eaba CMP dword ptr [EBP + -0x4],0x0 */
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
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[2]));  /* 0040eabe MOV dword ptr [EBP + -0x10],EDX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 0040eac1 MOV dword ptr [EBP + -0x24],EDX */
    if (!c->eflags_zf) { c->eip = 0x40eac4u; recomp_jump(c, 0x40ead3u); return; }  /* 0040eac4 JNE 0x40ead3 */
    c->eip = 0x40eac4u; recomp_jump(c, 0x40eac6u); return;
}
void fn_0040eac6(X86 *RECOMP_CTX c) {
    {   /* 0040eac6 CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40eac9u; recomp_jump(c, 0x40ead3u); return; }  /* 0040eac9 JNE 0x40ead3 */
    c->eip = 0x40eac9u; recomp_jump(c, 0x40eacbu); return;
}
void fn_0040eacb(X86 *RECOMP_CTX c) {
    {   /* 0040eacb DEC dword ptr [EBP + -0x8] */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eace MOV BL,byte ptr [EDI] */
    {   /* 0040ead0 INC EDI */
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
    c->eip = 0x40ead1u; recomp_jump(c, 0x40eac6u); return;  /* 0040ead1 JMP 0x40eac6 */
}
void fn_0040ead3(X86 *RECOMP_CTX c) {
    {   /* 0040ead3 CMP dword ptr [0x4148e4],EDX */
        uint32_t ad_ = 0x4148e4u;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ead9u; recomp_jump(c, 0x40eaecu); return; }  /* 0040ead9 JLE 0x40eaec */
    c->eip = 0x40ead9u; recomp_jump(c, 0x40eadbu); return;
}
void fn_0040eadb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040eadb MOVZX EAX,BL */
    {   /* 0040eade PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eadf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eae0 CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eae5u);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40eae5u) return;
    }
    c->eip = 0x40eae0u; recomp_jump(c, 0x40eae5u); return;
}
void fn_0040eae5(X86 *RECOMP_CTX c) {
    {   /* 0040eae5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040eae6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040eae7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eae9 POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    c->eip = 0x40eaeau; recomp_jump(c, 0x40eafau); return;  /* 0040eaea JMP 0x40eafa */
}
void fn_0040eaec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4146d8u);  /* 0040eaec MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040eaf2 MOVZX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040eaf5 MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040eaf8 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040eafa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eafcu; recomp_jump(c, 0x40eb1au); return; }  /* 0040eafc JE 0x40eb1a */
    c->eip = 0x40eafcu; recomp_jump(c, 0x40eafeu); return;
}
void fn_0040eafa(X86 *RECOMP_CTX c) {
    {   /* 0040eafa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eafcu; recomp_jump(c, 0x40eb1au); return; }  /* 0040eafc JE 0x40eb1a */
    c->eip = 0x40eafcu; recomp_jump(c, 0x40eafeu); return;
}
void fn_0040eafe(X86 *RECOMP_CTX c) {
    {   /* 0040eafe CMP dword ptr [EBP + -0x4],0x19 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0x19u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40eb02u; recomp_jump(c, 0x40eb15u); return; }  /* 0040eb02 JAE 0x40eb15 */
    c->eip = 0x40eb02u; recomp_jump(c, 0x40eb04u); return;
}
void fn_0040eb04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 0040eb04 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0040eb07 INC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 0040eb0a SUB BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040eb0d INC dword ptr [EBP + -0xc] */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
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
    {   /* 0040eb10 DEC dword ptr [EBP + -0x8] */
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
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0040eb13 MOV byte ptr [EAX],BL */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eb15 MOV BL,byte ptr [EDI] */
    {   /* 0040eb17 INC EDI */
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
    c->eip = 0x40eb18u; recomp_jump(c, 0x40ead3u); return;  /* 0040eb18 JMP 0x40ead3 */
}
void fn_0040eb15(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eb15 MOV BL,byte ptr [EDI] */
    {   /* 0040eb17 INC EDI */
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
    c->eip = 0x40eb18u; recomp_jump(c, 0x40ead3u); return;  /* 0040eb18 JMP 0x40ead3 */
}
void fn_0040eb1a(X86 *RECOMP_CTX c) {
    {   /* 0040eb1a CMP BL,0x2b */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eb1du; recomp_jump(c, 0x40ea2du); return; }  /* 0040eb1d JE 0x40ea2d */
    c->eip = 0x40eb1du; recomp_jump(c, 0x40eb23u); return;
}
void fn_0040eb23(X86 *RECOMP_CTX c) {
    {   /* 0040eb23 CMP BL,0x2d */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eb26u; recomp_jump(c, 0x40ea2du); return; }  /* 0040eb26 JE 0x40ea2d */
    c->eip = 0x40eb26u; recomp_jump(c, 0x40eb2cu); return;
}
void fn_0040eb2c(X86 *RECOMP_CTX c) {
    c->eip = 0x40eb2cu; recomp_jump(c, 0x40ea06u); return;  /* 0040eb2c JMP 0x40ea06 */
}
void fn_0040eb31(X86 *RECOMP_CTX c) {
    {   /* 0040eb31 CMP dword ptr [0x4148e4],EDX */
        uint32_t ad_ = 0x4148e4u;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 0040eb37 MOV dword ptr [EBP + -0x24],EDX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40eb3au; recomp_jump(c, 0x40eb4du); return; }  /* 0040eb3a JLE 0x40eb4d */
    c->eip = 0x40eb3au; recomp_jump(c, 0x40eb3cu); return;
}
void fn_0040eb3c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040eb3c MOVZX EAX,BL */
    {   /* 0040eb3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eb40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eb41 CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eb46u);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40eb46u) return;
    }
    c->eip = 0x40eb41u; recomp_jump(c, 0x40eb46u); return;
}
void fn_0040eb46(X86 *RECOMP_CTX c) {
    {   /* 0040eb46 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040eb47 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040eb48 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eb4a POP EDX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[2] = v_;
    }
    c->eip = 0x40eb4bu; recomp_jump(c, 0x40eb5bu); return;  /* 0040eb4b JMP 0x40eb5b */
}
void fn_0040eb4d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4146d8u);  /* 0040eb4d MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040eb53 MOVZX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040eb56 MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040eb59 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040eb5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eb5du; recomp_jump(c, 0x40ec0du); return; }  /* 0040eb5d JE 0x40ec0d */
    c->eip = 0x40eb5du; recomp_jump(c, 0x40eb63u); return;
}
void fn_0040eb5b(X86 *RECOMP_CTX c) {
    {   /* 0040eb5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eb5du; recomp_jump(c, 0x40ec0du); return; }  /* 0040eb5d JE 0x40ec0d */
    c->eip = 0x40eb5du; recomp_jump(c, 0x40eb63u); return;
}
void fn_0040eb63(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040eb63 MOV EAX,ESI */
    c->eip = 0x40eb65u; recomp_jump(c, 0x40ebbeu); return;  /* 0040eb65 JMP 0x40ebbe */
}
void fn_0040eb67(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0xfffffffeu);  /* 0040eb67 LEA ECX,dword ptr [EDI + -0x2] */
    {   /* 0040eb6a CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0040eb6d MOV dword ptr [EBP + 0x10],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40eb70u; recomp_jump(c, 0x40eb77u); return; }  /* 0040eb70 JL 0x40eb77 */
    c->eip = 0x40eb70u; recomp_jump(c, 0x40eb72u); return;
}
void fn_0040eb72(X86 *RECOMP_CTX c) {
    {   /* 0040eb72 CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40eb75u; recomp_jump(c, 0x40ebbbu); return; }  /* 0040eb75 JLE 0x40ebbb */
    c->eip = 0x40eb75u; recomp_jump(c, 0x40eb77u); return;
}
void fn_0040eb77(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0040eb77 MOVSX EAX,BL */
    {   /* 0040eb7a SUB EAX,0x2b */
        uint32_t a_ = c->r[0], b_ = 0x2bu;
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
    if (c->eflags_zf) { c->eip = 0x40eb7du; recomp_jump(c, 0x40ebf3u); return; }  /* 0040eb7d JE 0x40ebf3 */
    c->eip = 0x40eb7du; recomp_jump(c, 0x40eb7fu); return;
}
void fn_0040eb7f(X86 *RECOMP_CTX c) {
    {   /* 0040eb7f DEC EAX */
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
    {   /* 0040eb80 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x40eb81u; recomp_jump(c, 0x40ebe7u); return; }  /* 0040eb81 JE 0x40ebe7 */
    c->eip = 0x40eb81u; recomp_jump(c, 0x40eb83u); return;
}
void fn_0040eb83(X86 *RECOMP_CTX c) {
    {   /* 0040eb83 SUB EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    if (!c->eflags_zf) { c->eip = 0x40eb86u; recomp_jump(c, 0x40ec9bu); return; }  /* 0040eb86 JNE 0x40ec9b */
    c->eip = 0x40eb86u; recomp_jump(c, 0x40eb8cu); return;
}
void fn_0040eb8c(X86 *RECOMP_CTX c) {
    {   /* 0040eb8c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40eb8eu; recomp_jump(c, 0x40ebf5u); return;  /* 0040eb8e JMP 0x40ebf5 */
}
void fn_0040eb90(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[2]));  /* 0040eb90 MOV dword ptr [EBP + -0x20],EDX */
    {   /* 0040eb93 CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40eb96u; recomp_jump(c, 0x40eb9du); return; }  /* 0040eb96 JNE 0x40eb9d */
    c->eip = 0x40eb96u; recomp_jump(c, 0x40eb98u); return;
}
void fn_0040eb93(X86 *RECOMP_CTX c) {
    {   /* 0040eb93 CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40eb96u; recomp_jump(c, 0x40eb9du); return; }  /* 0040eb96 JNE 0x40eb9d */
    c->eip = 0x40eb96u; recomp_jump(c, 0x40eb98u); return;
}
void fn_0040eb98(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040eb98 MOV BL,byte ptr [EDI] */
    {   /* 0040eb9a INC EDI */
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
    c->eip = 0x40eb9bu; recomp_jump(c, 0x40eb93u); return;  /* 0040eb9b JMP 0x40eb93 */
}
void fn_0040eb9d(X86 *RECOMP_CTX c) {
    {   /* 0040eb9d CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40eba0u; recomp_jump(c, 0x40ec98u); return; }  /* 0040eba0 JL 0x40ec98 */
    c->eip = 0x40eba0u; recomp_jump(c, 0x40eba6u); return;
}
void fn_0040eba6(X86 *RECOMP_CTX c) {
    {   /* 0040eba6 CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40eba9u; recomp_jump(c, 0x40ec98u); return; }  /* 0040eba9 JG 0x40ec98 */
    c->eip = 0x40eba9u; recomp_jump(c, 0x40ebafu); return;
}
void fn_0040ebaf(X86 *RECOMP_CTX c) {
    c->eip = 0x40ebafu; recomp_jump(c, 0x40ebbbu); return;  /* 0040ebaf JMP 0x40ebbb */
}
void fn_0040ebb1(X86 *RECOMP_CTX c) {
    {   /* 0040ebb1 CMP BL,0x31 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40ebb4u; recomp_jump(c, 0x40ebc4u); return; }  /* 0040ebb4 JL 0x40ebc4 */
    c->eip = 0x40ebb4u; recomp_jump(c, 0x40ebb6u); return;
}
void fn_0040ebb6(X86 *RECOMP_CTX c) {
    {   /* 0040ebb6 CMP BL,0x39 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x39u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40ebb9u; recomp_jump(c, 0x40ebc4u); return; }  /* 0040ebb9 JG 0x40ebc4 */
    c->eip = 0x40ebb9u; recomp_jump(c, 0x40ebbbu); return;
}
void fn_0040ebbb(X86 *RECOMP_CTX c) {
    {   /* 0040ebbb PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ebbd POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040ebbe DEC EDI */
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
    c->eip = 0x40ebbfu; recomp_jump(c, 0x40e97cu); return;  /* 0040ebbf JMP 0x40e97c */
}
void fn_0040ebbd(X86 *RECOMP_CTX c) {
    {   /* 0040ebbd POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040ebbe DEC EDI */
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
    c->eip = 0x40ebbfu; recomp_jump(c, 0x40e97cu); return;  /* 0040ebbf JMP 0x40e97c */
}
void fn_0040ebbe(X86 *RECOMP_CTX c) {
    {   /* 0040ebbe DEC EDI */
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
    c->eip = 0x40ebbfu; recomp_jump(c, 0x40e97cu); return;  /* 0040ebbf JMP 0x40e97c */
}
void fn_0040ebc4(X86 *RECOMP_CTX c) {
    {   /* 0040ebc4 CMP BL,0x30 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ebc7u; recomp_jump(c, 0x40ec0du); return; }  /* 0040ebc7 JNE 0x40ec0d */
    c->eip = 0x40ebc7u; recomp_jump(c, 0x40ebc9u); return;
}
void fn_0040ebc9(X86 *RECOMP_CTX c) {
    c->eip = 0x40ebc9u; recomp_jump(c, 0x40eb8cu); return;  /* 0040ebc9 JMP 0x40eb8c */
}
void fn_0040ebcb(X86 *RECOMP_CTX c) {
    {   /* 0040ebcb CMP dword ptr [EBP + 0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x40ebcfu; recomp_jump(c, 0x40ebfbu); return; }  /* 0040ebcf JE 0x40ebfb */
    c->eip = 0x40ebcfu; recomp_jump(c, 0x40ebd1u); return;
}
void fn_0040ebd1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0040ebd1 MOVSX EAX,BL */
    c->r[1] = (c->r[7] + 0xffffffffu);  /* 0040ebd4 LEA ECX,dword ptr [EDI + -0x1] */
    {   /* 0040ebd7 SUB EAX,0x2b */
        uint32_t a_ = c->r[0], b_ = 0x2bu;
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0040ebda MOV dword ptr [EBP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x40ebddu; recomp_jump(c, 0x40ebf3u); return; }  /* 0040ebdd JE 0x40ebf3 */
    c->eip = 0x40ebddu; recomp_jump(c, 0x40ebdfu); return;
}
void fn_0040ebdf(X86 *RECOMP_CTX c) {
    {   /* 0040ebdf DEC EAX */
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
    {   /* 0040ebe0 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x40ebe1u; recomp_jump(c, 0x40ec9bu); return; }  /* 0040ebe1 JNE 0x40ec9b */
    c->eip = 0x40ebe1u; recomp_jump(c, 0x40ebe7u); return;
}
void fn_0040ebe7(X86 *RECOMP_CTX c) {
    {   /* 0040ebe7 OR dword ptr [EBP + -0x18],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ebeb PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ebed POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40ebeeu; recomp_jump(c, 0x40e97cu); return;  /* 0040ebee JMP 0x40e97c */
}
void fn_0040ebf3(X86 *RECOMP_CTX c) {
    {   /* 0040ebf3 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ebf5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40ebf6u; recomp_jump(c, 0x40e97cu); return;  /* 0040ebf6 JMP 0x40e97c */
}
void fn_0040ebf5(X86 *RECOMP_CTX c) {
    {   /* 0040ebf5 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40ebf6u; recomp_jump(c, 0x40e97cu); return;  /* 0040ebf6 JMP 0x40e97c */
}
void fn_0040ebfb(X86 *RECOMP_CTX c) {
    {   /* 0040ebfb PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ebfd DEC EDI */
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
    {   /* 0040ebfe POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040ebff CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec02u; recomp_jump(c, 0x40ec9du); return; }  /* 0040ec02 JE 0x40ec9d */
    c->eip = 0x40ec02u; recomp_jump(c, 0x40ec08u); return;
}
void fn_0040ebff(X86 *RECOMP_CTX c) {
    {   /* 0040ebff CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec02u; recomp_jump(c, 0x40ec9du); return; }  /* 0040ec02 JE 0x40ec9d */
    c->eip = 0x40ec02u; recomp_jump(c, 0x40ec08u); return;
}
void fn_0040ec08(X86 *RECOMP_CTX c) {
    c->eip = 0x40ec08u; recomp_jump(c, 0x40e97cu); return;  /* 0040ec08 JMP 0x40e97c */
}
void fn_0040ec0d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0040ec0d MOV EDI,dword ptr [EBP + 0x10] */
    c->eip = 0x40ec10u; recomp_jump(c, 0x40ec9du); return;  /* 0040ec10 JMP 0x40ec9d */
}
void fn_0040ec15(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(0x1u));  /* 0040ec15 MOV dword ptr [EBP + -0x20],0x1 */
    {   /* 0040ec1c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ec1e CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ec25u; recomp_jump(c, 0x40ec36u); return; }  /* 0040ec25 JLE 0x40ec36 */
    c->eip = 0x40ec25u; recomp_jump(c, 0x40ec27u); return;
}
void fn_0040ec1e(X86 *RECOMP_CTX c) {
    {   /* 0040ec1e CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ec25u; recomp_jump(c, 0x40ec36u); return; }  /* 0040ec25 JLE 0x40ec36 */
    c->eip = 0x40ec25u; recomp_jump(c, 0x40ec27u); return;
}
void fn_0040ec27(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ec27 MOVZX EAX,BL */
    {   /* 0040ec2a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ec2c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ec2d CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ec32u);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40ec32u) return;
    }
    c->eip = 0x40ec2du; recomp_jump(c, 0x40ec32u); return;
}
void fn_0040ec32(X86 *RECOMP_CTX c) {
    {   /* 0040ec32 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ec33 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40ec34u; recomp_jump(c, 0x40ec45u); return;  /* 0040ec34 JMP 0x40ec45 */
}
void fn_0040ec36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4146d8u);  /* 0040ec36 MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ec3c MOVZX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040ec3f MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040ec42 AND EAX,0x4 */
        uint32_t r_ = (c->r[0] & 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ec45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec47u; recomp_jump(c, 0x40ec65u); return; }  /* 0040ec47 JE 0x40ec65 */
    c->eip = 0x40ec47u; recomp_jump(c, 0x40ec49u); return;
}
void fn_0040ec45(X86 *RECOMP_CTX c) {
    {   /* 0040ec45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec47u; recomp_jump(c, 0x40ec65u); return; }  /* 0040ec47 JE 0x40ec65 */
    c->eip = 0x40ec47u; recomp_jump(c, 0x40ec49u); return;
}
void fn_0040ec49(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0040ec49 MOVSX ECX,BL */
    c->r[0] = (c->r[6] + c->r[6] * 4u);  /* 0040ec4c LEA EAX,dword ptr [ESI + ESI*0x4] */
    c->r[6] = (c->r[1] + c->r[0] * 2u + 0xffffffd0u);  /* 0040ec4f LEA ESI,dword ptr [ECX + EAX*0x2 + -0x30] */
    {   /* 0040ec53 CMP ESI,0x1450 */
        uint32_t a_ = c->r[6], b_ = 0x1450u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40ec59u; recomp_jump(c, 0x40ec60u); return; }  /* 0040ec59 JG 0x40ec60 */
    c->eip = 0x40ec59u; recomp_jump(c, 0x40ec5bu); return;
}
void fn_0040ec5b(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040ec5b MOV BL,byte ptr [EDI] */
    {   /* 0040ec5d INC EDI */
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
    c->eip = 0x40ec5eu; recomp_jump(c, 0x40ec1eu); return;  /* 0040ec5e JMP 0x40ec1e */
}
void fn_0040ec60(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1451u;  /* 0040ec60 MOV ESI,0x1451 */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0040ec65 MOV dword ptr [EBP + -0x1c],ESI */
    {   /* 0040ec68 CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec80u); return; }  /* 0040ec6f JLE 0x40ec80 */
    c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec71u); return;
}
void fn_0040ec65(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[6]));  /* 0040ec65 MOV dword ptr [EBP + -0x1c],ESI */
    {   /* 0040ec68 CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec80u); return; }  /* 0040ec6f JLE 0x40ec80 */
    c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec71u); return;
}
void fn_0040ec68(X86 *RECOMP_CTX c) {
    {   /* 0040ec68 CMP dword ptr [0x4148e4],0x1 */
        uint32_t ad_ = 0x4148e4u;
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec80u); return; }  /* 0040ec6f JLE 0x40ec80 */
    c->eip = 0x40ec6fu; recomp_jump(c, 0x40ec71u); return;
}
void fn_0040ec71(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ec71 MOVZX EAX,BL */
    {   /* 0040ec74 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ec76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ec77 CALL 0x408e11 */
        c->r[4] -= 4; wr32(c->r[4], 0x40ec7cu);
        recomp_call(c, 0x408e11u);
        if (c->eip != 0x40ec7cu) return;
    }
    c->eip = 0x40ec77u; recomp_jump(c, 0x40ec7cu); return;
}
void fn_0040ec7c(X86 *RECOMP_CTX c) {
    {   /* 0040ec7c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ec7d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40ec7eu; recomp_jump(c, 0x40ec8fu); return;  /* 0040ec7e JMP 0x40ec8f */
}
void fn_0040ec80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x4146d8u);  /* 0040ec80 MOV ECX,dword ptr [0x4146d8] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0040ec86 MOVZX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 2u))) & 0xffu);  /* 0040ec89 MOV AL,byte ptr [ECX + EAX*0x2] */
    {   /* 0040ec8c AND EAX,0x4 */
        uint32_t r_ = (c->r[0] & 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ec8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec91u; recomp_jump(c, 0x40ec98u); return; }  /* 0040ec91 JE 0x40ec98 */
    c->eip = 0x40ec91u; recomp_jump(c, 0x40ec93u); return;
}
void fn_0040ec8f(X86 *RECOMP_CTX c) {
    {   /* 0040ec8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40ec91u; recomp_jump(c, 0x40ec98u); return; }  /* 0040ec91 JE 0x40ec98 */
    c->eip = 0x40ec91u; recomp_jump(c, 0x40ec93u); return;
}
void fn_0040ec93(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[7])) & 0xffu);  /* 0040ec93 MOV BL,byte ptr [EDI] */
    {   /* 0040ec95 INC EDI */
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
    c->eip = 0x40ec96u; recomp_jump(c, 0x40ec68u); return;  /* 0040ec96 JMP 0x40ec68 */
}
void fn_0040ec98(X86 *RECOMP_CTX c) {
    {   /* 0040ec98 DEC EDI */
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
    c->eip = 0x40ec99u; recomp_jump(c, 0x40ec9du); return;  /* 0040ec99 JMP 0x40ec9d */
}
void fn_0040ec9b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0040ec9b MOV EDI,ECX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ec9d MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040eca0 CMP dword ptr [EBP + -0x10],0x0 */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0040eca4 MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x40eca6u; recomp_jump(c, 0x40ed85u); return; }  /* 0040eca6 JE 0x40ed85 */
    c->eip = 0x40eca6u; recomp_jump(c, 0x40ecacu); return;
}
void fn_0040ec9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040ec9d MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040eca0 CMP dword ptr [EBP + -0x10],0x0 */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0040eca4 MOV dword ptr [EAX],EDI */
    if (c->eflags_zf) { c->eip = 0x40eca6u; recomp_jump(c, 0x40ed85u); return; }  /* 0040eca6 JE 0x40ed85 */
    c->eip = 0x40eca6u; recomp_jump(c, 0x40ecacu); return;
}
void fn_0040ecac(X86 *RECOMP_CTX c) {
    {   /* 0040ecac PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ecae POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0040ecaf CMP dword ptr [EBP + -0x4],EAX */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40ecb2u; recomp_jump(c, 0x40ecc9u); return; }  /* 0040ecb2 JBE 0x40ecc9 */
    c->eip = 0x40ecb2u; recomp_jump(c, 0x40ecb4u); return;
}
void fn_0040ecb4(X86 *RECOMP_CTX c) {
    {   /* 0040ecb4 CMP byte ptr [EBP + -0x45],0x5 */
        uint32_t ad_ = (c->r[5] + 0xffffffbbu);
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40ecb8u; recomp_jump(c, 0x40ecbdu); return; }  /* 0040ecb8 JL 0x40ecbd */
    c->eip = 0x40ecb8u; recomp_jump(c, 0x40ecbau); return;
}
void fn_0040ecba(X86 *RECOMP_CTX c) {
    {   /* 0040ecba INC byte ptr [EBP + -0x45] */
        uint32_t ad_ = (c->r[5] + 0xffffffbbu);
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040ecbd MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 0040ecc0 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0040ecc3 DEC EAX */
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
    {   /* 0040ecc4 INC dword ptr [EBP + -0x8] */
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
    c->eip = 0x40ecc7u; recomp_jump(c, 0x40ecccu); return;  /* 0040ecc7 JMP 0x40eccc */
}
void fn_0040ecbd(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040ecbd MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 0040ecc0 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0040ecc3 DEC EAX */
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
    {   /* 0040ecc4 INC dword ptr [EBP + -0x8] */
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
    c->eip = 0x40ecc7u; recomp_jump(c, 0x40ecccu); return;  /* 0040ecc7 JMP 0x40eccc */
}
void fn_0040ecc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff4u));  /* 0040ecc9 MOV EAX,dword ptr [EBP + -0xc] */
    {   /* 0040eccc CMP dword ptr [EBP + -0x4],0x0 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40ecd0u; recomp_jump(c, 0x40ed7bu); return; }  /* 0040ecd0 JBE 0x40ed7b */
    c->eip = 0x40ecd0u; recomp_jump(c, 0x40ecd6u); return;
}
void fn_0040eccc(X86 *RECOMP_CTX c) {
    {   /* 0040eccc CMP dword ptr [EBP + -0x4],0x0 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40ecd0u; recomp_jump(c, 0x40ed7bu); return; }  /* 0040ecd0 JBE 0x40ed7b */
    c->eip = 0x40ecd0u; recomp_jump(c, 0x40ecd6u); return;
}
void fn_0040ecd6(X86 *RECOMP_CTX c) {
    {   /* 0040ecd6 DEC EAX */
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
    {   /* 0040ecd7 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x40ecdau; recomp_jump(c, 0x40ece4u); return; }  /* 0040ecda JNE 0x40ece4 */
    c->eip = 0x40ecdau; recomp_jump(c, 0x40ecdcu); return;
}
void fn_0040ecdc(X86 *RECOMP_CTX c) {
    {   /* 0040ecdc DEC dword ptr [EBP + -0x4] */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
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
    {   /* 0040ecdf INC dword ptr [EBP + -0x8] */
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
    c->eip = 0x40ece2u; recomp_jump(c, 0x40ecd6u); return;  /* 0040ece2 JMP 0x40ecd6 */
}
void fn_0040ece4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffc0u);  /* 0040ece4 LEA EAX,dword ptr [EBP + -0x40] */
    {   /* 0040ece7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffa4u);  /* 0040ece8 LEA EAX,dword ptr [EBP + -0x5c] */
    {   /* 0040eceb PUSH dword ptr [EBP + -0x4] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffffcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ecee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ecef CALL 0x40e85e */
        c->r[4] -= 4; wr32(c->r[4], 0x40ecf4u);
        recomp_call(c, 0x40e85eu);
        if (c->eip != 0x40ecf4u) return;
    }
    c->eip = 0x40ecefu; recomp_jump(c, 0x40ecf4u); return;
}
void fn_0040ecf4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 0040ecf4 MOV EAX,dword ptr [EBP + -0x1c] */
    {   /* 0040ecf7 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ecf9 ADD ESP,0xc */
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
    {   /* 0040ecfc CMP dword ptr [EBP + -0x18],ECX */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40ecffu; recomp_jump(c, 0x40ed03u); return; }  /* 0040ecff JGE 0x40ed03 */
    c->eip = 0x40ecffu; recomp_jump(c, 0x40ed01u); return;
}
void fn_0040ed01(X86 *RECOMP_CTX c) {
    {   /* 0040ed01 NEG EAX */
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
    {   /* 0040ed03 ADD EAX,dword ptr [EBP + -0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xfffffff8u));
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
    {   /* 0040ed06 CMP dword ptr [EBP + -0x20],ECX */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ed09u; recomp_jump(c, 0x40ed0eu); return; }  /* 0040ed09 JNE 0x40ed0e */
    c->eip = 0x40ed09u; recomp_jump(c, 0x40ed0bu); return;
}
void fn_0040ed03(X86 *RECOMP_CTX c) {
    {   /* 0040ed03 ADD EAX,dword ptr [EBP + -0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xfffffff8u));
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
    {   /* 0040ed06 CMP dword ptr [EBP + -0x20],ECX */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ed09u; recomp_jump(c, 0x40ed0eu); return; }  /* 0040ed09 JNE 0x40ed0e */
    c->eip = 0x40ed09u; recomp_jump(c, 0x40ed0bu); return;
}
void fn_0040ed0b(X86 *RECOMP_CTX c) {
    {   /* 0040ed0b ADD EAX,dword ptr [EBP + 0x18] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0x18u));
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
    {   /* 0040ed0e CMP dword ptr [EBP + -0x24],ECX */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ed11u; recomp_jump(c, 0x40ed16u); return; }  /* 0040ed11 JNE 0x40ed16 */
    c->eip = 0x40ed11u; recomp_jump(c, 0x40ed13u); return;
}
void fn_0040ed0e(X86 *RECOMP_CTX c) {
    {   /* 0040ed0e CMP dword ptr [EBP + -0x24],ECX */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ed11u; recomp_jump(c, 0x40ed16u); return; }  /* 0040ed11 JNE 0x40ed16 */
    c->eip = 0x40ed11u; recomp_jump(c, 0x40ed13u); return;
}
void fn_0040ed13(X86 *RECOMP_CTX c) {
    {   /* 0040ed13 SUB EAX,dword ptr [EBP + 0x1c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0x1cu));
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
    {   /* 0040ed16 CMP EAX,0x1450 */
        uint32_t a_ = c->r[0], b_ = 0x1450u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ed1bu; recomp_jump(c, 0x40ed4du); return; }  /* 0040ed1b JLE 0x40ed4d */
    c->eip = 0x40ed1bu; recomp_jump(c, 0x40ed1du); return;
}
void fn_0040ed16(X86 *RECOMP_CTX c) {
    {   /* 0040ed16 CMP EAX,0x1450 */
        uint32_t a_ = c->r[0], b_ = 0x1450u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ed1bu; recomp_jump(c, 0x40ed4du); return; }  /* 0040ed1b JLE 0x40ed4d */
    c->eip = 0x40ed1bu; recomp_jump(c, 0x40ed1du); return;
}
void fn_0040ed1d(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(0x1u));  /* 0040ed1d MOV dword ptr [EBP + -0x2c],0x1 */
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 0040ed24 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0040ed27 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0040ed2a MOV EAX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0040ed2d MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0040ed30 CMP dword ptr [EBP + -0x2c],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40ed34u; recomp_jump(c, 0x40ed96u); return; }  /* 0040ed34 JE 0x40ed96 */
    c->eip = 0x40ed34u; recomp_jump(c, 0x40ed36u); return;
}
void fn_0040ed24(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 0040ed24 MOV EBX,dword ptr [EBP + 0x10] */
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0040ed27 MOV ESI,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0040ed2a MOV EAX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0040ed2d MOV EDX,dword ptr [EBP + 0x10] */
    {   /* 0040ed30 CMP dword ptr [EBP + -0x2c],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40ed34u; recomp_jump(c, 0x40ed96u); return; }  /* 0040ed34 JE 0x40ed96 */
    c->eip = 0x40ed34u; recomp_jump(c, 0x40ed36u); return;
}
void fn_0040ed30(X86 *RECOMP_CTX c) {
    {   /* 0040ed30 CMP dword ptr [EBP + -0x2c],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40ed34u; recomp_jump(c, 0x40ed96u); return; }  /* 0040ed34 JE 0x40ed96 */
    c->eip = 0x40ed34u; recomp_jump(c, 0x40ed36u); return;
}
void fn_0040ed36(X86 *RECOMP_CTX c) {
    {   /* 0040ed36 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x7fffu;  /* 0040ed38 MOV EAX,0x7fff */
    c->r[6] = 0x80000000u;  /* 0040ed3d MOV ESI,0x80000000 */
    {   /* 0040ed42 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(0x2u));  /* 0040ed44 MOV dword ptr [EBP + -0x14],0x2 */
    c->eip = 0x40ed4bu; recomp_jump(c, 0x40edabu); return;  /* 0040ed4b JMP 0x40edab */
}
void fn_0040ed4d(X86 *RECOMP_CTX c) {
    {   /* 0040ed4d CMP EAX,0xffffebb0 */
        uint32_t a_ = c->r[0], b_ = 0xffffebb0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40ed52u; recomp_jump(c, 0x40ed5du); return; }  /* 0040ed52 JGE 0x40ed5d */
    c->eip = 0x40ed52u; recomp_jump(c, 0x40ed54u); return;
}
void fn_0040ed54(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(0x1u));  /* 0040ed54 MOV dword ptr [EBP + -0x30],0x1 */
    c->eip = 0x40ed5bu; recomp_jump(c, 0x40ed24u); return;  /* 0040ed5b JMP 0x40ed24 */
}
void fn_0040ed5d(X86 *RECOMP_CTX c) {
    {   /* 0040ed5d PUSH dword ptr [EBP + 0x14] */
        uint32_t v_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ed60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffc0u);  /* 0040ed61 LEA EAX,dword ptr [EBP + -0x40] */
    {   /* 0040ed64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ed65 CALL 0x40f5de */
        c->r[4] -= 4; wr32(c->r[4], 0x40ed6au);
        recomp_call(c, 0x40f5deu);
        if (c->eip != 0x40ed6au) return;
    }
    c->eip = 0x40ed65u; recomp_jump(c, 0x40ed6au); return;
}
void fn_0040ed6a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffc0u));  /* 0040ed6a MOV EDX,dword ptr [EBP + -0x40] */
    c->r[3] = rd32((c->r[5] + 0xffffffc2u));  /* 0040ed6d MOV EBX,dword ptr [EBP + -0x3e] */
    c->r[6] = rd32((c->r[5] + 0xffffffc6u));  /* 0040ed70 MOV ESI,dword ptr [EBP + -0x3a] */
    c->r[0] = rd32((c->r[5] + 0xffffffcau));  /* 0040ed73 MOV EAX,dword ptr [EBP + -0x36] */
    {   /* 0040ed76 ADD ESP,0xc */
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
    c->eip = 0x40ed79u; recomp_jump(c, 0x40ed30u); return;  /* 0040ed79 JMP 0x40ed30 */
}
void fn_0040ed7b(X86 *RECOMP_CTX c) {
    {   /* 0040ed7b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed7d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed7f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed81 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40ed83u; recomp_jump(c, 0x40ed30u); return;  /* 0040ed83 JMP 0x40ed30 */
}
void fn_0040ed85(X86 *RECOMP_CTX c) {
    {   /* 0040ed85 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed87 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed89 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed8b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(0x4u));  /* 0040ed8d MOV dword ptr [EBP + -0x14],0x4 */
    c->eip = 0x40ed94u; recomp_jump(c, 0x40edabu); return;  /* 0040ed94 JMP 0x40edab */
}
void fn_0040ed96(X86 *RECOMP_CTX c) {
    {   /* 0040ed96 CMP dword ptr [EBP + -0x30],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffd0u);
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
    if (c->eflags_zf) { c->eip = 0x40ed9au; recomp_jump(c, 0x40edabu); return; }  /* 0040ed9a JE 0x40edab */
    c->eip = 0x40ed9au; recomp_jump(c, 0x40ed9cu); return;
}
void fn_0040ed9c(X86 *RECOMP_CTX c) {
    {   /* 0040ed9c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ed9e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040eda0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040eda2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(0x1u));  /* 0040eda4 MOV dword ptr [EBP + -0x14],0x1 */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040edab MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0040edae OR EAX,dword ptr [EBP + -0x28] */
        uint32_t r_ = (c->r[0] | rd32((c->r[5] + 0xffffffd8u))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040edb1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[1] + 0x6u), (uint32_t)(c->r[6]));  /* 0040edb2 MOV dword ptr [ECX + 0x6],ESI */
    wr32((c->r[1] + 0x2u), (uint32_t)(c->r[3]));  /* 0040edb5 MOV dword ptr [ECX + 0x2],EBX */
    wr16((c->r[1] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0040edb8 MOV word ptr [ECX + 0xa],AX */
    c->r[0] = rd32((c->r[5] + 0xffffffecu));  /* 0040edbc MOV EAX,dword ptr [EBP + -0x14] */
    {   /* 0040edbf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr16(c->r[1], (uint16_t)((uint16_t)c->r[2]));  /* 0040edc0 MOV word ptr [ECX],DX */
    {   /* 0040edc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040edc4 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040edc5 RET */
}
void fn_0040edab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040edab MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0040edae OR EAX,dword ptr [EBP + -0x28] */
        uint32_t r_ = (c->r[0] | rd32((c->r[5] + 0xffffffd8u))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040edb1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[1] + 0x6u), (uint32_t)(c->r[6]));  /* 0040edb2 MOV dword ptr [ECX + 0x6],ESI */
    wr32((c->r[1] + 0x2u), (uint32_t)(c->r[3]));  /* 0040edb5 MOV dword ptr [ECX + 0x2],EBX */
    wr16((c->r[1] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0040edb8 MOV word ptr [ECX + 0xa],AX */
    c->r[0] = rd32((c->r[5] + 0xffffffecu));  /* 0040edbc MOV EAX,dword ptr [EBP + -0x14] */
    {   /* 0040edbf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr16(c->r[1], (uint16_t)((uint16_t)c->r[2]));  /* 0040edc0 MOV word ptr [ECX],DX */
    {   /* 0040edc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040edc4 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040edc5 RET */
}
void fn_0040edf6(X86 *RECOMP_CTX c) {
    {   /* 0040edf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040edf7 MOV EBP,ESP */
    {   /* 0040edf9 SUB ESP,0x1c */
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
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0040edfc MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0040edff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x1cu));  /* 0040ee00 MOV EBX,dword ptr [EBP + 0x1c] */
    {   /* 0040ee03 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0040ee04 MOV ECX,EAX */
    c->r[6] = 0x7fffu;  /* 0040ee06 MOV ESI,0x7fff */
    {   /* 0040ee0b AND ECX,0x8000 */
        uint32_t r_ = (c->r[1] & 0x8000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ee11 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ee13 TEST CX,CX */
        uint32_t r_ = ((uint16_t)c->r[1] & (uint16_t)c->r[1]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ee16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xffffffe4u), (uint8_t)(0xccu));  /* 0040ee17 MOV byte ptr [EBP + -0x1c],0xcc */
    wr8((c->r[5] + 0xffffffe5u), (uint8_t)(0xccu));  /* 0040ee1b MOV byte ptr [EBP + -0x1b],0xcc */
    wr8((c->r[5] + 0xffffffe6u), (uint8_t)(0xccu));  /* 0040ee1f MOV byte ptr [EBP + -0x1a],0xcc */
    wr8((c->r[5] + 0xffffffe7u), (uint8_t)(0xccu));  /* 0040ee23 MOV byte ptr [EBP + -0x19],0xcc */
    wr8((c->r[5] + 0xffffffe8u), (uint8_t)(0xccu));  /* 0040ee27 MOV byte ptr [EBP + -0x18],0xcc */
    wr8((c->r[5] + 0xffffffe9u), (uint8_t)(0xccu));  /* 0040ee2b MOV byte ptr [EBP + -0x17],0xcc */
    wr8((c->r[5] + 0xffffffeau), (uint8_t)(0xccu));  /* 0040ee2f MOV byte ptr [EBP + -0x16],0xcc */
    wr8((c->r[5] + 0xffffffebu), (uint8_t)(0xccu));  /* 0040ee33 MOV byte ptr [EBP + -0x15],0xcc */
    wr8((c->r[5] + 0xffffffecu), (uint8_t)(0xccu));  /* 0040ee37 MOV byte ptr [EBP + -0x14],0xcc */
    wr8((c->r[5] + 0xffffffedu), (uint8_t)(0xccu));  /* 0040ee3b MOV byte ptr [EBP + -0x13],0xcc */
    wr8((c->r[5] + 0xffffffeeu), (uint8_t)(0xfbu));  /* 0040ee3f MOV byte ptr [EBP + -0x12],0xfb */
    wr8((c->r[5] + 0xffffffefu), (uint8_t)(0x3fu));  /* 0040ee43 MOV byte ptr [EBP + -0x11],0x3f */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 0040ee47 MOV dword ptr [EBP + -0x4],0x1 */
    c->r[2] = c->r[0];  /* 0040ee4e MOV EDX,EAX */
    if (c->eflags_zf) { c->eip = 0x40ee50u; recomp_jump(c, 0x40ee58u); return; }  /* 0040ee50 JE 0x40ee58 */
    c->eip = 0x40ee50u; recomp_jump(c, 0x40ee52u); return;
}
void fn_0040ee52(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x2u), (uint8_t)(0x2du));  /* 0040ee52 MOV byte ptr [EBX + 0x2],0x2d */
    c->eip = 0x40ee56u; recomp_jump(c, 0x40ee5cu); return;  /* 0040ee56 JMP 0x40ee5c */
}
void fn_0040ee58(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 0040ee58 MOV byte ptr [EBX + 0x2],0x20 */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0040ee5c MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0040ee5f TEST DX,DX */
        uint32_t r_ = ((uint16_t)c->r[2] & (uint16_t)c->r[2]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ee62u; recomp_jump(c, 0x40ee82u); return; }  /* 0040ee62 JNE 0x40ee82 */
    c->eip = 0x40ee62u; recomp_jump(c, 0x40ee64u); return;
}
void fn_0040ee5c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0040ee5c MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0040ee5f TEST DX,DX */
        uint32_t r_ = ((uint16_t)c->r[2] & (uint16_t)c->r[2]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ee62u; recomp_jump(c, 0x40ee82u); return; }  /* 0040ee62 JNE 0x40ee82 */
    c->eip = 0x40ee62u; recomp_jump(c, 0x40ee64u); return;
}
void fn_0040ee64(X86 *RECOMP_CTX c) {
    {   /* 0040ee64 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40ee66u; recomp_jump(c, 0x40ee82u); return; }  /* 0040ee66 JNE 0x40ee82 */
    c->eip = 0x40ee66u; recomp_jump(c, 0x40ee68u); return;
}
void fn_0040ee68(X86 *RECOMP_CTX c) {
    {   /* 0040ee68 CMP dword ptr [EBP + 0x8],EDI */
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
    if (!c->eflags_zf) { c->eip = 0x40ee6bu; recomp_jump(c, 0x40ee82u); return; }  /* 0040ee6b JNE 0x40ee82 */
    c->eip = 0x40ee6bu; recomp_jump(c, 0x40ee6du); return;
}
void fn_0040ee6d(X86 *RECOMP_CTX c) {
    {   /* 0040ee6d AND word ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 0040ee71 MOV byte ptr [EBX + 0x2],0x20 */
    wr8((c->r[3] + 0x3u), (uint8_t)(0x1u));  /* 0040ee75 MOV byte ptr [EBX + 0x3],0x1 */
    wr8((c->r[3] + 0x4u), (uint8_t)(0x30u));  /* 0040ee79 MOV byte ptr [EBX + 0x4],0x30 */
    c->eip = 0x40ee7du; recomp_jump(c, 0x40f080u); return;  /* 0040ee7d JMP 0x40f080 */
}
void fn_0040ee82(X86 *RECOMP_CTX c) {
    {   /* 0040ee82 CMP DX,SI */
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
    if (!c->eflags_zf) { c->eip = 0x40ee85u; recomp_jump(c, 0x40ef01u); return; }  /* 0040ee85 JNE 0x40ef01 */
    c->eip = 0x40ee85u; recomp_jump(c, 0x40ee87u); return;
}
void fn_0040ee87(X86 *RECOMP_CTX c) {
    c->r[0] = 0x80000000u;  /* 0040ee87 MOV EAX,0x80000000 */
    wr16(c->r[3], (uint16_t)(0x1u));  /* 0040ee8c MOV word ptr [EBX],0x1 */
    {   /* 0040ee91 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x40ee93u; recomp_jump(c, 0x40ee9bu); return; }  /* 0040ee93 JNE 0x40ee9b */
    c->eip = 0x40ee93u; recomp_jump(c, 0x40ee95u); return;
}
void fn_0040ee95(X86 *RECOMP_CTX c) {
    {   /* 0040ee95 CMP dword ptr [EBP + 0x8],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40ee99u; recomp_jump(c, 0x40eeaau); return; }  /* 0040ee99 JE 0x40eeaa */
    c->eip = 0x40ee99u; recomp_jump(c, 0x40ee9bu); return;
}
void fn_0040ee9b(X86 *RECOMP_CTX c) {
    {   /* 0040ee9b TEST EDI,0x40000000 */
        uint32_t r_ = (c->r[7] & 0x40000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40eea1u; recomp_jump(c, 0x40eeaau); return; }  /* 0040eea1 JNE 0x40eeaa */
    c->eip = 0x40eea1u; recomp_jump(c, 0x40eea3u); return;
}
void fn_0040eea3(X86 *RECOMP_CTX c) {
    {   /* 0040eea3 PUSH 0x4128ac */
        uint32_t v_ = 0x4128acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40eea8u; recomp_jump(c, 0x40eef0u); return;  /* 0040eea8 JMP 0x40eef0 */
}
void fn_0040eeaa(X86 *RECOMP_CTX c) {
    {   /* 0040eeaa TEST CX,CX */
        uint32_t r_ = ((uint16_t)c->r[1] & (uint16_t)c->r[1]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40eeadu; recomp_jump(c, 0x40eec4u); return; }  /* 0040eead JE 0x40eec4 */
    c->eip = 0x40eeadu; recomp_jump(c, 0x40eeafu); return;
}
void fn_0040eeaf(X86 *RECOMP_CTX c) {
    {   /* 0040eeaf CMP EDI,0xc0000000 */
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
    if (!c->eflags_zf) { c->eip = 0x40eeb5u; recomp_jump(c, 0x40eec4u); return; }  /* 0040eeb5 JNE 0x40eec4 */
    c->eip = 0x40eeb5u; recomp_jump(c, 0x40eeb7u); return;
}
void fn_0040eeb7(X86 *RECOMP_CTX c) {
    {   /* 0040eeb7 CMP dword ptr [EBP + 0x8],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40eebbu; recomp_jump(c, 0x40eeebu); return; }  /* 0040eebb JNE 0x40eeeb */
    c->eip = 0x40eebbu; recomp_jump(c, 0x40eebdu); return;
}
void fn_0040eebd(X86 *RECOMP_CTX c) {
    {   /* 0040eebd PUSH 0x4128a4 */
        uint32_t v_ = 0x4128a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40eec2u; recomp_jump(c, 0x40eed3u); return;  /* 0040eec2 JMP 0x40eed3 */
}
void fn_0040eec4(X86 *RECOMP_CTX c) {
    {   /* 0040eec4 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x40eec6u; recomp_jump(c, 0x40eeebu); return; }  /* 0040eec6 JNE 0x40eeeb */
    c->eip = 0x40eec6u; recomp_jump(c, 0x40eec8u); return;
}
void fn_0040eec8(X86 *RECOMP_CTX c) {
    {   /* 0040eec8 CMP dword ptr [EBP + 0x8],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x40eeccu; recomp_jump(c, 0x40eeebu); return; }  /* 0040eecc JNE 0x40eeeb */
    c->eip = 0x40eeccu; recomp_jump(c, 0x40eeceu); return;
}
void fn_0040eece(X86 *RECOMP_CTX c) {
    {   /* 0040eece PUSH 0x41289c */
        uint32_t v_ = 0x41289cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x4u);  /* 0040eed3 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0040eed6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eed7 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eedcu);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40eedcu) return;
    }
    c->eip = 0x40eed7u; recomp_jump(c, 0x40eedcu); return;
}
void fn_0040eed3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0040eed3 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0040eed6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eed7 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eedcu);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40eedcu) return;
    }
    c->eip = 0x40eed7u; recomp_jump(c, 0x40eedcu); return;
}
void fn_0040eedc(X86 *RECOMP_CTX c) {
    {   /* 0040eedc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8((c->r[3] + 0x3u), (uint8_t)(0x5u));  /* 0040eedd MOV byte ptr [EBX + 0x3],0x5 */
    {   /* 0040eee1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040eee2 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40eee6u; recomp_jump(c, 0x40f059u); return;  /* 0040eee6 JMP 0x40f059 */
}
void fn_0040eee2(X86 *RECOMP_CTX c) {
    {   /* 0040eee2 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40eee6u; recomp_jump(c, 0x40f059u); return;  /* 0040eee6 JMP 0x40f059 */
}
void fn_0040eeeb(X86 *RECOMP_CTX c) {
    {   /* 0040eeeb PUSH 0x412894 */
        uint32_t v_ = 0x412894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x4u);  /* 0040eef0 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0040eef3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eef4 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eef9u);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40eef9u) return;
    }
    c->eip = 0x40eef4u; recomp_jump(c, 0x40eef9u); return;
}
void fn_0040eef0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0040eef0 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0040eef3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040eef4 CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eef9u);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40eef9u) return;
    }
    c->eip = 0x40eef4u; recomp_jump(c, 0x40eef9u); return;
}
void fn_0040eef9(X86 *RECOMP_CTX c) {
    {   /* 0040eef9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8((c->r[3] + 0x3u), (uint8_t)(0x6u));  /* 0040eefa MOV byte ptr [EBX + 0x3],0x6 */
    {   /* 0040eefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40eeffu; recomp_jump(c, 0x40eee2u); return;  /* 0040eeff JMP 0x40eee2 */
}
void fn_0040ef01(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[2]);  /* 0040ef01 MOVZX EAX,DX */
    c->r[1] = c->r[7];  /* 0040ef04 MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0040ef06 MOV ESI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 0040ef08 SHR ECX,0x18 */
    c->r[0] = imul2_32_f(c, c->r[0], 0x4d10u);  /* 0040ef0b IMUL EAX,EAX,0x4d10 */
    c->r[6] = shr32_f(c, c->r[6], 0x8u);  /* 0040ef11 SHR ESI,0x8 */
    {   /* 0040ef14 AND word ptr [EBP + -0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040ef19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + c->r[1] * 2u);  /* 0040ef1b LEA ECX,dword ptr [ESI + ECX*0x2] */
    wr16((c->r[5] + 0xfffffffau), (uint16_t)((uint16_t)c->r[2]));  /* 0040ef1e MOV word ptr [EBP + -0x6],DX */
    c->r[1] = imul2_32_f(c, c->r[1], 0x4du);  /* 0040ef22 IMUL ECX,ECX,0x4d */
    wr32((c->r[5] + 0xfffffff6u), (uint32_t)(c->r[7]));  /* 0040ef25 MOV dword ptr [EBP + -0xa],EDI */
    c->r[6] = (c->r[1] + c->r[0] + 0xecbced0cu);  /* 0040ef28 LEA ESI,dword ptr [ECX + EAX*0x1 + -0x134312f4] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040ef2f MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = sar32_f(c, c->r[6], 0x10u);  /* 0040ef32 SAR ESI,0x10 */
    wr32((c->r[5] + 0xfffffff2u), (uint32_t)(c->r[0]));  /* 0040ef35 MOV dword ptr [EBP + -0xe],EAX */
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[6]);  /* 0040ef38 MOVSX EAX,SI */
    {   /* 0040ef3b NEG EAX */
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
    {   /* 0040ef3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040ef3e LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040ef41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ef42 CALL 0x40f5de */
        c->r[4] -= 4; wr32(c->r[4], 0x40ef47u);
        recomp_call(c, 0x40f5deu);
        if (c->eip != 0x40ef47u) return;
    }
    c->eip = 0x40ef42u; recomp_jump(c, 0x40ef47u); return;
}
void fn_0040ef47(X86 *RECOMP_CTX c) {
    {   /* 0040ef47 ADD ESP,0xc */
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
    {   /* 0040ef4a CMP word ptr [EBP + -0x6],0x3fff */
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
    if (c->eflags_cf) { c->eip = 0x40ef50u; recomp_jump(c, 0x40ef62u); return; }  /* 0040ef50 JB 0x40ef62 */
    c->eip = 0x40ef50u; recomp_jump(c, 0x40ef52u); return;
}
void fn_0040ef52(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffe4u);  /* 0040ef52 LEA EAX,dword ptr [EBP + -0x1c] */
    {   /* 0040ef55 INC ESI */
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
    {   /* 0040ef56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040ef57 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040ef5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ef5b CALL 0x40f3be */
        c->r[4] -= 4; wr32(c->r[4], 0x40ef60u);
        recomp_call(c, 0x40f3beu);
        if (c->eip != 0x40ef60u) return;
    }
    c->eip = 0x40ef5bu; recomp_jump(c, 0x40ef60u); return;
}
void fn_0040ef60(X86 *RECOMP_CTX c) {
    {   /* 0040ef60 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ef61 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040ef62 TEST byte ptr [EBP + 0x18],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x18u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[3], (uint16_t)((uint16_t)c->r[6]));  /* 0040ef66 MOV word ptr [EBX],SI */
    if (c->eflags_zf) { c->eip = 0x40ef69u; recomp_jump(c, 0x40ef7cu); return; }  /* 0040ef69 JE 0x40ef7c */
    c->eip = 0x40ef69u; recomp_jump(c, 0x40ef6bu); return;
}
void fn_0040ef62(X86 *RECOMP_CTX c) {
    {   /* 0040ef62 TEST byte ptr [EBP + 0x18],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x18u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[3], (uint16_t)((uint16_t)c->r[6]));  /* 0040ef66 MOV word ptr [EBX],SI */
    if (c->eflags_zf) { c->eip = 0x40ef69u; recomp_jump(c, 0x40ef7cu); return; }  /* 0040ef69 JE 0x40ef7c */
    c->eip = 0x40ef69u; recomp_jump(c, 0x40ef6bu); return;
}
void fn_0040ef6b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 0040ef6b MOV EDI,dword ptr [EBP + 0x14] */
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[6]);  /* 0040ef6e MOVSX EAX,SI */
    {   /* 0040ef71 ADD EDI,EAX */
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
    {   /* 0040ef73 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40ef75u; recomp_jump(c, 0x40ef7fu); return; }  /* 0040ef75 JG 0x40ef7f */
    c->eip = 0x40ef75u; recomp_jump(c, 0x40ef77u); return;
}
void fn_0040ef77(X86 *RECOMP_CTX c) {
    c->eip = 0x40ef77u; recomp_jump(c, 0x40ee6du); return;  /* 0040ef77 JMP 0x40ee6d */
}
void fn_0040ef7c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x14u));  /* 0040ef7c MOV EDI,dword ptr [EBP + 0x14] */
    {   /* 0040ef7f CMP EDI,0x15 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ef82u; recomp_jump(c, 0x40ef87u); return; }  /* 0040ef82 JLE 0x40ef87 */
    c->eip = 0x40ef82u; recomp_jump(c, 0x40ef84u); return;
}
void fn_0040ef7f(X86 *RECOMP_CTX c) {
    {   /* 0040ef7f CMP EDI,0x15 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40ef82u; recomp_jump(c, 0x40ef87u); return; }  /* 0040ef82 JLE 0x40ef87 */
    c->eip = 0x40ef82u; recomp_jump(c, 0x40ef84u); return;
}
void fn_0040ef84(X86 *RECOMP_CTX c) {
    {   /* 0040ef84 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040ef86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0xfffffffau)));  /* 0040ef87 MOVZX ESI,word ptr [EBP + -0x6] */
    {   /* 0040ef8b SUB ESI,0x3ffe */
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
    {   /* 0040ef91 AND word ptr [EBP + -0x6],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffau);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(0x8u));  /* 0040ef96 MOV dword ptr [EBP + 0x1c],0x8 */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040ef9d LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040efa1 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efa6u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40efa6u) return;
    }
    c->eip = 0x40efa1u; recomp_jump(c, 0x40efa6u); return;
}
void fn_0040ef87(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0xfffffffau)));  /* 0040ef87 MOVZX ESI,word ptr [EBP + -0x6] */
    {   /* 0040ef8b SUB ESI,0x3ffe */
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
    {   /* 0040ef91 AND word ptr [EBP + -0x6],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffau);
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(0x8u));  /* 0040ef96 MOV dword ptr [EBP + 0x1c],0x8 */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040ef9d LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040efa1 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efa6u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40efa6u) return;
    }
    c->eip = 0x40efa1u; recomp_jump(c, 0x40efa6u); return;
}
void fn_0040ef9d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040ef9d LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040efa1 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efa6u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40efa6u) return;
    }
    c->eip = 0x40efa1u; recomp_jump(c, 0x40efa6u); return;
}
void fn_0040efa6(X86 *RECOMP_CTX c) {
    {   /* 0040efa6 DEC dword ptr [EBP + 0x1c] */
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
    {   /* 0040efa9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40efaau; recomp_jump(c, 0x40ef9du); return; }  /* 0040efaa JNE 0x40ef9d */
    c->eip = 0x40efaau; recomp_jump(c, 0x40efacu); return;
}
void fn_0040efac(X86 *RECOMP_CTX c) {
    {   /* 0040efac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40efaeu; recomp_jump(c, 0x40efc7u); return; }  /* 0040efae JGE 0x40efc7 */
    c->eip = 0x40efaeu; recomp_jump(c, 0x40efb0u); return;
}
void fn_0040efb0(X86 *RECOMP_CTX c) {
    {   /* 0040efb0 NEG ESI */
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
    {   /* 0040efb2 AND ESI,0xff */
        uint32_t r_ = (c->r[6] & 0xffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40efb8u; recomp_jump(c, 0x40efc7u); return; }  /* 0040efb8 JLE 0x40efc7 */
    c->eip = 0x40efb8u; recomp_jump(c, 0x40efbau); return;
}
void fn_0040efba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040efba LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040efbe CALL 0x40e831 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efc3u);
        recomp_call(c, 0x40e831u);
        if (c->eip != 0x40efc3u) return;
    }
    c->eip = 0x40efbeu; recomp_jump(c, 0x40efc3u); return;
}
void fn_0040efc3(X86 *RECOMP_CTX c) {
    {   /* 0040efc3 DEC ESI */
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
    {   /* 0040efc4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40efc5u; recomp_jump(c, 0x40efbau); return; }  /* 0040efc5 JNE 0x40efba */
    c->eip = 0x40efc5u; recomp_jump(c, 0x40efc7u); return;
}
void fn_0040efc7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x1u);  /* 0040efc7 LEA ECX,dword ptr [EDI + 0x1] */
    c->r[0] = (c->r[3] + 0x4u);  /* 0040efca LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0040efcd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 0040efcf MOV dword ptr [EBP + 0x1c],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40efd2u; recomp_jump(c, 0x40f024u); return; }  /* 0040efd2 JLE 0x40f024 */
    c->eip = 0x40efd2u; recomp_jump(c, 0x40efd4u); return;
}
void fn_0040efd4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x14u), (uint32_t)(c->r[1]));  /* 0040efd4 MOV dword ptr [EBP + 0x14],ECX */
    c->r[6] = (c->r[5] + 0xfffffff0u);  /* 0040efd7 LEA ESI,dword ptr [EBP + -0x10] */
    c->r[7] = (c->r[5] + 0x8u);  /* 0040efda LEA EDI,dword ptr [EBP + 0x8] */
    movsd(c);  /* 0040efdd MOVSD */
    movsd(c);  /* 0040efde MOVSD */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040efdf LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efe2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 0040efe3 MOVSD */
    {   /* 0040efe4 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efe9u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40efe9u) return;
    }
    c->eip = 0x40efe4u; recomp_jump(c, 0x40efe9u); return;
}
void fn_0040efd7(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0xfffffff0u);  /* 0040efd7 LEA ESI,dword ptr [EBP + -0x10] */
    c->r[7] = (c->r[5] + 0x8u);  /* 0040efda LEA EDI,dword ptr [EBP + 0x8] */
    movsd(c);  /* 0040efdd MOVSD */
    movsd(c);  /* 0040efde MOVSD */
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040efdf LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efe2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    movsd(c);  /* 0040efe3 MOVSD */
    {   /* 0040efe4 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efe9u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40efe9u) return;
    }
    c->eip = 0x40efe4u; recomp_jump(c, 0x40efe9u); return;
}
void fn_0040efe9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040efe9 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040efec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040efed CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40eff2u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40eff2u) return;
    }
    c->eip = 0x40efedu; recomp_jump(c, 0x40eff2u); return;
}
void fn_0040eff2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 0040eff2 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 0040eff5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040eff6 LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040eff9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040effa CALL 0x40e7a5 */
        c->r[4] -= 4; wr32(c->r[4], 0x40efffu);
        recomp_call(c, 0x40e7a5u);
        if (c->eip != 0x40efffu) return;
    }
    c->eip = 0x40effau; recomp_jump(c, 0x40efffu); return;
}
void fn_0040efff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffff0u);  /* 0040efff LEA EAX,dword ptr [EBP + -0x10] */
    {   /* 0040f002 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f003 CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f008u);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40f008u) return;
    }
    c->eip = 0x40f003u; recomp_jump(c, 0x40f008u); return;
}
void fn_0040f008(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xfffffffbu))) & 0xffu);  /* 0040f008 MOV AL,byte ptr [EBP + -0x5] */
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 0040f00b MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 0040f00e AND byte ptr [EBP + -0x5],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffbu);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f012 ADD ESP,0x14 */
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
    {   /* 0040f015 ADD AL,0x30 */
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
    {   /* 0040f017 INC dword ptr [EBP + 0x1c] */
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
    {   /* 0040f01a DEC dword ptr [EBP + 0x14] */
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
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0040f01d MOV byte ptr [ECX],AL */
    if (!c->eflags_zf) { c->eip = 0x40f01fu; recomp_jump(c, 0x40efd7u); return; }  /* 0040f01f JNE 0x40efd7 */
    c->eip = 0x40f01fu; recomp_jump(c, 0x40f021u); return;
}
void fn_0040f021(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 0040f021 MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xffffffffu))) & 0xffu);  /* 0040f024 MOV CL,byte ptr [EAX + -0x1] */
    {   /* 0040f027 DEC EAX */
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
    {   /* 0040f028 DEC EAX */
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
    {   /* 0040f029 CMP CL,0x35 */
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
    c->r[1] = (c->r[3] + 0x4u);  /* 0040f02c LEA ECX,dword ptr [EBX + 0x4] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40f02fu; recomp_jump(c, 0x40f061u); return; }  /* 0040f02f JL 0x40f061 */
    c->eip = 0x40f02fu; recomp_jump(c, 0x40f031u); return;
}
void fn_0040f024(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xffffffffu))) & 0xffu);  /* 0040f024 MOV CL,byte ptr [EAX + -0x1] */
    {   /* 0040f027 DEC EAX */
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
    {   /* 0040f028 DEC EAX */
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
    {   /* 0040f029 CMP CL,0x35 */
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
    c->r[1] = (c->r[3] + 0x4u);  /* 0040f02c LEA ECX,dword ptr [EBX + 0x4] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40f02fu; recomp_jump(c, 0x40f061u); return; }  /* 0040f02f JL 0x40f061 */
    c->eip = 0x40f02fu; recomp_jump(c, 0x40f031u); return;
}
void fn_0040f031(X86 *RECOMP_CTX c) {
    {   /* 0040f031 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x40f033u; recomp_jump(c, 0x40f044u); return; }  /* 0040f033 JB 0x40f044 */
    c->eip = 0x40f033u; recomp_jump(c, 0x40f035u); return;
}
void fn_0040f035(X86 *RECOMP_CTX c) {
    {   /* 0040f035 CMP byte ptr [EAX],0x39 */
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
    if (!c->eflags_zf) { c->eip = 0x40f038u; recomp_jump(c, 0x40f040u); return; }  /* 0040f038 JNE 0x40f040 */
    c->eip = 0x40f038u; recomp_jump(c, 0x40f03au); return;
}
void fn_0040f03a(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x30u));  /* 0040f03a MOV byte ptr [EAX],0x30 */
    {   /* 0040f03d DEC EAX */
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
    c->eip = 0x40f03eu; recomp_jump(c, 0x40f031u); return;  /* 0040f03e JMP 0x40f031 */
}
void fn_0040f040(X86 *RECOMP_CTX c) {
    {   /* 0040f040 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x40f042u; recomp_jump(c, 0x40f048u); return; }  /* 0040f042 JAE 0x40f048 */
    c->eip = 0x40f042u; recomp_jump(c, 0x40f044u); return;
}
void fn_0040f044(X86 *RECOMP_CTX c) {
    {   /* 0040f044 INC EAX */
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
    {   /* 0040f045 INC word ptr [EBX] */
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
    {   /* 0040f048 INC byte ptr [EAX] */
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
    {   /* 0040f04a SUB AL,BL */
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
    {   /* 0040f04c SUB AL,0x3 */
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
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 0040f04e MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0040f051 MOVSX EAX,AL */
    {   /* 0040f054 AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f059 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040f05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f05f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f060 RET */
}
void fn_0040f048(X86 *RECOMP_CTX c) {
    {   /* 0040f048 INC byte ptr [EAX] */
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
    {   /* 0040f04a SUB AL,BL */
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
    {   /* 0040f04c SUB AL,0x3 */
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
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 0040f04e MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0040f051 MOVSX EAX,AL */
    {   /* 0040f054 AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f059 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040f05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f05f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f060 RET */
}
void fn_0040f04a(X86 *RECOMP_CTX c) {
    {   /* 0040f04a SUB AL,BL */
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
    {   /* 0040f04c SUB AL,0x3 */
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
    wr8((c->r[3] + 0x3u), (uint8_t)((uint8_t)c->r[0]));  /* 0040f04e MOV byte ptr [EBX + 0x3],AL */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0040f051 MOVSX EAX,AL */
    {   /* 0040f054 AND byte ptr [EAX + EBX*0x1 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[3] + 0x4u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f059 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040f05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f05f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f060 RET */
}
void fn_0040f059(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f059 MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040f05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f05f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f060 RET */
}
void fn_0040f05c(X86 *RECOMP_CTX c) {
    {   /* 0040f05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f05e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f05f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f060 RET */
}
void fn_0040f061(X86 *RECOMP_CTX c) {
    {   /* 0040f061 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x40f063u; recomp_jump(c, 0x40f071u); return; }  /* 0040f063 JB 0x40f071 */
    c->eip = 0x40f063u; recomp_jump(c, 0x40f065u); return;
}
void fn_0040f065(X86 *RECOMP_CTX c) {
    {   /* 0040f065 CMP byte ptr [EAX],0x30 */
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
    if (!c->eflags_zf) { c->eip = 0x40f068u; recomp_jump(c, 0x40f06du); return; }  /* 0040f068 JNE 0x40f06d */
    c->eip = 0x40f068u; recomp_jump(c, 0x40f06au); return;
}
void fn_0040f06a(X86 *RECOMP_CTX c) {
    {   /* 0040f06a DEC EAX */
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
    c->eip = 0x40f06bu; recomp_jump(c, 0x40f061u); return;  /* 0040f06b JMP 0x40f061 */
}
void fn_0040f06d(X86 *RECOMP_CTX c) {
    {   /* 0040f06d CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x40f06fu; recomp_jump(c, 0x40f04au); return; }  /* 0040f06f JAE 0x40f04a */
    c->eip = 0x40f06fu; recomp_jump(c, 0x40f071u); return;
}
void fn_0040f071(X86 *RECOMP_CTX c) {
    {   /* 0040f071 AND word ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
        uint32_t r_ = (rd16(ad_) & 0x0u) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[3] + 0x2u), (uint8_t)(0x20u));  /* 0040f075 MOV byte ptr [EBX + 0x2],0x20 */
    wr8((c->r[3] + 0x3u), (uint8_t)(0x1u));  /* 0040f079 MOV byte ptr [EBX + 0x3],0x1 */
    wr8(c->r[1], (uint8_t)(0x30u));  /* 0040f07d MOV byte ptr [ECX],0x30 */
    {   /* 0040f080 AND byte ptr [EBX + 0x5],0x0 */
        uint32_t ad_ = (c->r[3] + 0x5u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f084 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f086 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40f087u; recomp_jump(c, 0x40f05cu); return;  /* 0040f087 JMP 0x40f05c */
}
void fn_0040f080(X86 *RECOMP_CTX c) {
    {   /* 0040f080 AND byte ptr [EBX + 0x5],0x0 */
        uint32_t ad_ = (c->r[3] + 0x5u);
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f084 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f086 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40f087u; recomp_jump(c, 0x40f05cu); return;  /* 0040f087 JMP 0x40f05c */
}
void fn_0040f089(X86 *RECOMP_CTX c) {
    {   /* 0040f089 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f08a MOV EBP,ESP */
    {   /* 0040f08c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f08d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0040f08e MOV EDI,dword ptr [EBP + 0x8] */
    c->r[0] = c->r[7];  /* 0040f091 MOV EAX,EDI */
    {   /* 0040f093 DEC EAX */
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
    {   /* 0040f094 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x40f095u; recomp_jump(c, 0x40f0f0u); return; }  /* 0040f095 JE 0x40f0f0 */
    c->eip = 0x40f095u; recomp_jump(c, 0x40f097u); return;
}
void fn_0040f097(X86 *RECOMP_CTX c) {
    {   /* 0040f097 DEC EAX */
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
    {   /* 0040f098 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x40f099u; recomp_jump(c, 0x40f0e1u); return; }  /* 0040f099 JE 0x40f0e1 */
    c->eip = 0x40f099u; recomp_jump(c, 0x40f09bu); return;
}
void fn_0040f09b(X86 *RECOMP_CTX c) {
    {   /* 0040f09b SUB EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    if (c->eflags_zf) { c->eip = 0x40f09eu; recomp_jump(c, 0x40f0e1u); return; }  /* 0040f09e JE 0x40f0e1 */
    c->eip = 0x40f09eu; recomp_jump(c, 0x40f0a0u); return;
}
void fn_0040f0a0(X86 *RECOMP_CTX c) {
    {   /* 0040f0a0 SUB EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    if (c->eflags_zf) { c->eip = 0x40f0a3u; recomp_jump(c, 0x40f0e1u); return; }  /* 0040f0a3 JE 0x40f0e1 */
    c->eip = 0x40f0a3u; recomp_jump(c, 0x40f0a5u); return;
}
void fn_0040f0a5(X86 *RECOMP_CTX c) {
    {   /* 0040f0a5 SUB EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    if (c->eflags_zf) { c->eip = 0x40f0a8u; recomp_jump(c, 0x40f0d4u); return; }  /* 0040f0a8 JE 0x40f0d4 */
    c->eip = 0x40f0a8u; recomp_jump(c, 0x40f0aau); return;
}
void fn_0040f0aa(X86 *RECOMP_CTX c) {
    {   /* 0040f0aa SUB EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    if (c->eflags_zf) { c->eip = 0x40f0adu; recomp_jump(c, 0x40f0c7u); return; }  /* 0040f0ad JE 0x40f0c7 */
    c->eip = 0x40f0adu; recomp_jump(c, 0x40f0afu); return;
}
void fn_0040f0af(X86 *RECOMP_CTX c) {
    {   /* 0040f0af DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x40f0b0u; recomp_jump(c, 0x40f0bau); return; }  /* 0040f0b0 JE 0x40f0ba */
    c->eip = 0x40f0b0u; recomp_jump(c, 0x40f0b2u); return;
}
void fn_0040f0b2(X86 *RECOMP_CTX c) {
    {   /* 0040f0b2 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f0b5u; recomp_jump(c, 0x40f1b2u); return;  /* 0040f0b5 JMP 0x40f1b2 */
}
void fn_0040f0ba(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x417538u);  /* 0040f0ba MOV ESI,dword ptr [0x417538] */
    c->r[0] = 0x417538u;  /* 0040f0c0 MOV EAX,0x417538 */
    c->eip = 0x40f0c5u; recomp_jump(c, 0x40f0fbu); return;  /* 0040f0c5 JMP 0x40f0fb */
}
void fn_0040f0c7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x417534u);  /* 0040f0c7 MOV ESI,dword ptr [0x417534] */
    c->r[0] = 0x417534u;  /* 0040f0cd MOV EAX,0x417534 */
    c->eip = 0x40f0d2u; recomp_jump(c, 0x40f0fbu); return;  /* 0040f0d2 JMP 0x40f0fb */
}
void fn_0040f0d4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x41753cu);  /* 0040f0d4 MOV ESI,dword ptr [0x41753c] */
    c->r[0] = 0x41753cu;  /* 0040f0da MOV EAX,0x41753c */
    c->eip = 0x40f0dfu; recomp_jump(c, 0x40f0fbu); return;  /* 0040f0df JMP 0x40f0fb */
}
void fn_0040f0e1(X86 *RECOMP_CTX c) {
    {   /* 0040f0e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f0e2 CALL 0x40f1b6 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f0e7u);
        recomp_call(c, 0x40f1b6u);
        if (c->eip != 0x40f0e7u) return;
    }
    c->eip = 0x40f0e2u; recomp_jump(c, 0x40f0e7u); return;
}
void fn_0040f0e7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0040f0e7 MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 0040f0ea ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    {   /* 0040f0ed POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40f0eeu; recomp_jump(c, 0x40f0fbu); return;  /* 0040f0ee JMP 0x40f0fb */
}
void fn_0040f0f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x417530u);  /* 0040f0f0 MOV ESI,dword ptr [0x417530] */
    c->r[0] = 0x417530u;  /* 0040f0f6 MOV EAX,0x417530 */
    {   /* 0040f0fb CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f0feu; recomp_jump(c, 0x40f107u); return; }  /* 0040f0fe JNE 0x40f107 */
    c->eip = 0x40f0feu; recomp_jump(c, 0x40f100u); return;
}
void fn_0040f0fb(X86 *RECOMP_CTX c) {
    {   /* 0040f0fb CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f0feu; recomp_jump(c, 0x40f107u); return; }  /* 0040f0fe JNE 0x40f107 */
    c->eip = 0x40f0feu; recomp_jump(c, 0x40f100u); return;
}
void fn_0040f100(X86 *RECOMP_CTX c) {
    {   /* 0040f100 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f102u; recomp_jump(c, 0x40f1b2u); return;  /* 0040f102 JMP 0x40f1b2 */
}
void fn_0040f107(X86 *RECOMP_CTX c) {
    {   /* 0040f107 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f109u; recomp_jump(c, 0x40f112u); return; }  /* 0040f109 JNE 0x40f112 */
    c->eip = 0x40f109u; recomp_jump(c, 0x40f10bu); return;
}
void fn_0040f10b(X86 *RECOMP_CTX c) {
    {   /* 0040f10b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f10d CALL 0x407086 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f112u);
        recomp_call(c, 0x407086u);
        if (c->eip != 0x40f112u) return;
    }
    c->eip = 0x40f10du; recomp_jump(c, 0x40f112u); return;
}
void fn_0040f112(X86 *RECOMP_CTX c) {
    {   /* 0040f112 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f113 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f115 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f116 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f118u; recomp_jump(c, 0x40f124u); return; }  /* 0040f118 JE 0x40f124 */
    c->eip = 0x40f118u; recomp_jump(c, 0x40f11au); return;
}
void fn_0040f11a(X86 *RECOMP_CTX c) {
    {   /* 0040f11a CMP EDI,0xb */
        uint32_t a_ = c->r[7], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f11du; recomp_jump(c, 0x40f124u); return; }  /* 0040f11d JE 0x40f124 */
    c->eip = 0x40f11du; recomp_jump(c, 0x40f11fu); return;
}
void fn_0040f11f(X86 *RECOMP_CTX c) {
    {   /* 0040f11f CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f122u; recomp_jump(c, 0x40f14au); return; }  /* 0040f122 JNE 0x40f14a */
    c->eip = 0x40f122u; recomp_jump(c, 0x40f124u); return;
}
void fn_0040f124(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x4172f0u);  /* 0040f124 MOV EBX,dword ptr [0x4172f0] */
    {   /* 0040f12a AND dword ptr [0x4172f0],0x0 */
        uint32_t ad_ = 0x4172f0u;
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f131 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f133u; recomp_jump(c, 0x40f179u); return; }  /* 0040f133 JNE 0x40f179 */
    c->eip = 0x40f133u; recomp_jump(c, 0x40f135u); return;
}
void fn_0040f135(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0x416c0cu);  /* 0040f135 MOV EDX,dword ptr [0x416c0c] */
    wr32(0x416c0cu, (uint32_t)(0x8cu));  /* 0040f13b MOV dword ptr [0x416c0c],0x8c */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0040f145 MOV dword ptr [EBP + 0x8],EDX */
    c->eip = 0x40f148u; recomp_jump(c, 0x40f14du); return;  /* 0040f148 JMP 0x40f14d */
}
void fn_0040f14a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0040f14a MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0040f14d CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f14fu; recomp_jump(c, 0x40f179u); return; }  /* 0040f14f JNE 0x40f179 */
    c->eip = 0x40f14fu; recomp_jump(c, 0x40f151u); return;
}
void fn_0040f14d(X86 *RECOMP_CTX c) {
    {   /* 0040f14d CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f14fu; recomp_jump(c, 0x40f179u); return; }  /* 0040f14f JNE 0x40f179 */
    c->eip = 0x40f14fu; recomp_jump(c, 0x40f151u); return;
}
void fn_0040f151(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x416c00u);  /* 0040f151 MOV EAX,dword ptr [0x416c00] */
    c->r[1] = rd32(0x416c04u);  /* 0040f156 MOV ECX,dword ptr [0x416c04] */
    {   /* 0040f15c ADD ECX,EAX */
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
    {   /* 0040f15e CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f160u; recomp_jump(c, 0x40f180u); return; }  /* 0040f160 JGE 0x40f180 */
    c->eip = 0x40f160u; recomp_jump(c, 0x40f162u); return;
}
void fn_0040f162(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0040f162 LEA EDX,dword ptr [EAX + EAX*0x2] */
    {   /* 0040f165 SUB ECX,EAX */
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
    c->r[2] = (c->r[2] * 4u + 0x416b90u);  /* 0040f167 LEA EDX,dword ptr [EDX*0x4 + 0x416b90] */
L_0040f16e: ;
    {   /* 0040f16e AND dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f171 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    {   /* 0040f174 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040f16e; }  /* 0040f175 JNE 0x40f16e */
    c->eip = 0x40f175u; recomp_jump(c, 0x40f177u); return;
}
void fn_0040f16e(X86 *RECOMP_CTX c) {
L_0040f16e: ;
    {   /* 0040f16e AND dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f171 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    {   /* 0040f174 DEC ECX */
        uint32_t a_ = c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040f16e; }  /* 0040f175 JNE 0x40f16e */
    c->eip = 0x40f175u; recomp_jump(c, 0x40f177u); return;
}
void fn_0040f177(X86 *RECOMP_CTX c) {
    c->eip = 0x40f177u; recomp_jump(c, 0x40f180u); return;  /* 0040f177 JMP 0x40f180 */
}
void fn_0040f179(X86 *RECOMP_CTX c) {
    {   /* 0040f179 AND dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f17c CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f17eu; recomp_jump(c, 0x40f18eu); return; }  /* 0040f17e JNE 0x40f18e */
    c->eip = 0x40f17eu; recomp_jump(c, 0x40f180u); return;
}
void fn_0040f180(X86 *RECOMP_CTX c) {
    {   /* 0040f180 PUSH dword ptr [0x416c0c] */
        uint32_t v_ = rd32(0x416c0cu);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f186 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f188 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40f18au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f18au) return;
    }
    c->eip = 0x40f188u; recomp_jump(c, 0x40f18au); return;
}
void fn_0040f18a(X86 *RECOMP_CTX c) {
    {   /* 0040f18a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f18b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40f18cu; recomp_jump(c, 0x40f19cu); return;  /* 0040f18c JMP 0x40f19c */
}
void fn_0040f18e(X86 *RECOMP_CTX c) {
    {   /* 0040f18e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f18f CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40f191u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f191u) return;
    }
    c->eip = 0x40f18fu; recomp_jump(c, 0x40f191u); return;
}
void fn_0040f191(X86 *RECOMP_CTX c) {
    {   /* 0040f191 CMP EDI,0xb */
        uint32_t a_ = c->r[7], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f194 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40f195u; recomp_jump(c, 0x40f19cu); return; }  /* 0040f195 JE 0x40f19c */
    c->eip = 0x40f195u; recomp_jump(c, 0x40f197u); return;
}
void fn_0040f197(X86 *RECOMP_CTX c) {
    {   /* 0040f197 CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f19au; recomp_jump(c, 0x40f1afu); return; }  /* 0040f19a JNE 0x40f1af */
    c->eip = 0x40f19au; recomp_jump(c, 0x40f19cu); return;
}
void fn_0040f19c(X86 *RECOMP_CTX c) {
    {   /* 0040f19c CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0x4172f0u, (uint32_t)(c->r[3]));  /* 0040f19f MOV dword ptr [0x4172f0],EBX */
    if (!c->eflags_zf) { c->eip = 0x40f1a5u; recomp_jump(c, 0x40f1afu); return; }  /* 0040f1a5 JNE 0x40f1af */
    c->eip = 0x40f1a5u; recomp_jump(c, 0x40f1a7u); return;
}
void fn_0040f1a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040f1a7 MOV EAX,dword ptr [EBP + 0x8] */
    wr32(0x416c0cu, (uint32_t)(c->r[0]));  /* 0040f1aa MOV dword ptr [0x416c0c],EAX */
    {   /* 0040f1af XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f1b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f1b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f1b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f1b4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f1b5 RET */
}
void fn_0040f1af(X86 *RECOMP_CTX c) {
    {   /* 0040f1af XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f1b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f1b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f1b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f1b4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f1b5 RET */
}
void fn_0040f1b2(X86 *RECOMP_CTX c) {
    {   /* 0040f1b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f1b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f1b4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f1b5 RET */
}
void fn_0040f1b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0040f1b6 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(0x416c08u);  /* 0040f1ba MOV ECX,dword ptr [0x416c08] */
    {   /* 0040f1c0 CMP dword ptr [0x416b8c],EDX */
        uint32_t ad_ = 0x416b8cu;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f1c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x416b88u;  /* 0040f1c7 MOV EAX,0x416b88 */
    if (c->eflags_zf) { c->eip = 0x40f1ccu; recomp_jump(c, 0x40f1e4u); return; }  /* 0040f1cc JE 0x40f1e4 */
    c->eip = 0x40f1ccu; recomp_jump(c, 0x40f1ceu); return;
}
void fn_0040f1ce(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + c->r[1] * 2u);  /* 0040f1ce LEA ESI,dword ptr [ECX + ECX*0x2] */
    c->r[6] = (c->r[6] * 4u + 0x416b88u);  /* 0040f1d1 LEA ESI,dword ptr [ESI*0x4 + 0x416b88] */
    {   /* 0040f1d8 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0040f1db CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f1ddu; recomp_jump(c, 0x40f1e4u); return; }  /* 0040f1dd JAE 0x40f1e4 */
    c->eip = 0x40f1ddu; recomp_jump(c, 0x40f1dfu); return;
}
void fn_0040f1d8(X86 *RECOMP_CTX c) {
    {   /* 0040f1d8 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 0040f1db CMP EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f1ddu; recomp_jump(c, 0x40f1e4u); return; }  /* 0040f1dd JAE 0x40f1e4 */
    c->eip = 0x40f1ddu; recomp_jump(c, 0x40f1dfu); return;
}
void fn_0040f1df(X86 *RECOMP_CTX c) {
    {   /* 0040f1df CMP dword ptr [EAX + 0x4],EDX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f1e2u; recomp_jump(c, 0x40f1d8u); return; }  /* 0040f1e2 JNE 0x40f1d8 */
    c->eip = 0x40f1e2u; recomp_jump(c, 0x40f1e4u); return;
}
void fn_0040f1e4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 0040f1e4 LEA ECX,dword ptr [ECX + ECX*0x2] */
    {   /* 0040f1e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = (c->r[1] * 4u + 0x416b88u);  /* 0040f1e8 LEA ECX,dword ptr [ECX*0x4 + 0x416b88] */
    {   /* 0040f1ef CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x40f1f1u; recomp_jump(c, 0x40f1f8u); return; }  /* 0040f1f1 JAE 0x40f1f8 */
    c->eip = 0x40f1f1u; recomp_jump(c, 0x40f1f3u); return;
}
void fn_0040f1f3(X86 *RECOMP_CTX c) {
    {   /* 0040f1f3 CMP dword ptr [EAX + 0x4],EDX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f1f6u; recomp_jump(c, 0x40f1fau); return; }  /* 0040f1f6 JE 0x40f1fa */
    c->eip = 0x40f1f6u; recomp_jump(c, 0x40f1f8u); return;
}
void fn_0040f1f8(X86 *RECOMP_CTX c) {
    {   /* 0040f1f8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f1fa RET */
}
void fn_0040f1fa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f1fa RET */
}
void fn_0040f3be(X86 *RECOMP_CTX c) {
    {   /* 0040f3be PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f3bf MOV EBP,ESP */
    {   /* 0040f3c1 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    {   /* 0040f3c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0040f3c5 MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0040f3c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0040f3c9 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[3] + 0xau))) & 0xffffu);  /* 0040f3cc MOV CX,word ptr [EBX + 0xa] */
    {   /* 0040f3d0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3d2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 0040f3d3 MOV dword ptr [EBP + -0x14],EAX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 0040f3d6 MOV dword ptr [EBP + -0x24],EAX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 0040f3d9 MOV dword ptr [EBP + -0x20],EAX */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0040f3dc MOV dword ptr [EBP + -0x1c],EAX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0xau))) & 0xffffu);  /* 0040f3df MOV AX,word ptr [ESI + 0xa] */
    c->r[7] = c->r[1];  /* 0040f3e3 MOV EDI,ECX */
    c->r[2] = 0x7fffu;  /* 0040f3e5 MOV EDX,0x7fff */
    {   /* 0040f3ea XOR EDI,EAX */
        uint32_t r_ = (c->r[7] ^ c->r[0]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3ec AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3ee AND ECX,EDX */
        uint32_t r_ = (c->r[1] & c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3f0 AND EDI,0x8000 */
        uint32_t r_ = (c->r[7] & 0x8000u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3f6 CMP AX,0x7fff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x7fffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[1] + c->r[0]);  /* 0040f3fa LEA EDX,dword ptr [ECX + EAX*0x1] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0040f3fd MOV dword ptr [EBP + 0x8],EDX */
    if (!c->eflags_cf) { c->eip = 0x40f400u; recomp_jump(c, 0x40f5beu); return; }  /* 0040f400 JAE 0x40f5be */
    c->eip = 0x40f400u; recomp_jump(c, 0x40f406u); return;
}
void fn_0040f406(X86 *RECOMP_CTX c) {
    {   /* 0040f406 CMP CX,0x7fff */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0x7fffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f40bu; recomp_jump(c, 0x40f5beu); return; }  /* 0040f40b JAE 0x40f5be */
    c->eip = 0x40f40bu; recomp_jump(c, 0x40f411u); return;
}
void fn_0040f411(X86 *RECOMP_CTX c) {
    {   /* 0040f411 CMP DX,0xbffd */
        uint32_t a_ = (uint16_t)c->r[2], b_ = 0xbffdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40f416u; recomp_jump(c, 0x40f5beu); return; }  /* 0040f416 JA 0x40f5be */
    c->eip = 0x40f416u; recomp_jump(c, 0x40f41cu); return;
}
void fn_0040f41c(X86 *RECOMP_CTX c) {
    {   /* 0040f41c CMP DX,0x3fbf */
        uint32_t a_ = (uint16_t)c->r[2], b_ = 0x3fbfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40f421u; recomp_jump(c, 0x40f427u); return; }  /* 0040f421 JA 0x40f427 */
    c->eip = 0x40f421u; recomp_jump(c, 0x40f423u); return;
}
void fn_0040f423(X86 *RECOMP_CTX c) {
    {   /* 0040f423 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f425u; recomp_jump(c, 0x40f461u); return;  /* 0040f425 JMP 0x40f461 */
}
void fn_0040f427(X86 *RECOMP_CTX c) {
    {   /* 0040f427 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0x7fffffffu;  /* 0040f42a MOV EDX,0x7fffffff */
    if (!c->eflags_zf) { c->eip = 0x40f42fu; recomp_jump(c, 0x40f449u); return; }  /* 0040f42f JNE 0x40f449 */
    c->eip = 0x40f42fu; recomp_jump(c, 0x40f431u); return;
}
void fn_0040f431(X86 *RECOMP_CTX c) {
    {   /* 0040f431 INC dword ptr [EBP + 0x8] */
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
    {   /* 0040f434 TEST dword ptr [ESI + 0x8],EDX */
        uint32_t r_ = (rd32((c->r[6] + 0x8u)) & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f437u; recomp_jump(c, 0x40f449u); return; }  /* 0040f437 JNE 0x40f449 */
    c->eip = 0x40f437u; recomp_jump(c, 0x40f439u); return;
}
void fn_0040f439(X86 *RECOMP_CTX c) {
    {   /* 0040f439 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f43b CMP dword ptr [ESI + 0x4],EAX */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f43eu; recomp_jump(c, 0x40f44bu); return; }  /* 0040f43e JNE 0x40f44b */
    c->eip = 0x40f43eu; recomp_jump(c, 0x40f440u); return;
}
void fn_0040f440(X86 *RECOMP_CTX c) {
    {   /* 0040f440 CMP dword ptr [ESI],EAX */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f442u; recomp_jump(c, 0x40f44bu); return; }  /* 0040f442 JNE 0x40f44b */
    c->eip = 0x40f442u; recomp_jump(c, 0x40f444u); return;
}
void fn_0040f444(X86 *RECOMP_CTX c) {
    c->eip = 0x40f444u; recomp_jump(c, 0x40f5b8u); return;  /* 0040f444 JMP 0x40f5b8 */
}
void fn_0040f449(X86 *RECOMP_CTX c) {
    {   /* 0040f449 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f44b CMP CX,AX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f44eu; recomp_jump(c, 0x40f46eu); return; }  /* 0040f44e JNE 0x40f46e */
    c->eip = 0x40f44eu; recomp_jump(c, 0x40f450u); return;
}
void fn_0040f44b(X86 *RECOMP_CTX c) {
    {   /* 0040f44b CMP CX,AX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f44eu; recomp_jump(c, 0x40f46eu); return; }  /* 0040f44e JNE 0x40f46e */
    c->eip = 0x40f44eu; recomp_jump(c, 0x40f450u); return;
}
void fn_0040f450(X86 *RECOMP_CTX c) {
    {   /* 0040f450 INC dword ptr [EBP + 0x8] */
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
    {   /* 0040f453 TEST dword ptr [EBX + 0x8],EDX */
        uint32_t r_ = (rd32((c->r[3] + 0x8u)) & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f456u; recomp_jump(c, 0x40f46eu); return; }  /* 0040f456 JNE 0x40f46e */
    c->eip = 0x40f456u; recomp_jump(c, 0x40f458u); return;
}
void fn_0040f458(X86 *RECOMP_CTX c) {
    {   /* 0040f458 CMP dword ptr [EBX + 0x4],EAX */
        uint32_t ad_ = (c->r[3] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f45bu; recomp_jump(c, 0x40f46eu); return; }  /* 0040f45b JNE 0x40f46e */
    c->eip = 0x40f45bu; recomp_jump(c, 0x40f45du); return;
}
void fn_0040f45d(X86 *RECOMP_CTX c) {
    {   /* 0040f45d CMP dword ptr [EBX],EAX */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f45fu; recomp_jump(c, 0x40f46eu); return; }  /* 0040f45f JNE 0x40f46e */
    c->eip = 0x40f45fu; recomp_jump(c, 0x40f461u); return;
}
void fn_0040f461(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0040f461 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0040f464 MOV dword ptr [ESI + 0x4],EAX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0040f467 MOV dword ptr [ESI],EAX */
    c->eip = 0x40f469u; recomp_jump(c, 0x40f5d9u); return;  /* 0040f469 JMP 0x40f5d9 */
}
void fn_0040f46e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 0040f46e MOV dword ptr [EBP + -0x10],EAX */
    c->r[0] = (c->r[5] + 0xffffffe0u);  /* 0040f471 LEA EAX,dword ptr [EBP + -0x20] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0040f474 MOV dword ptr [EBP + -0x4],EAX */
    wr32((c->r[5] + 0xcu), (uint32_t)(0x5u));  /* 0040f477 MOV dword ptr [EBP + 0xc],0x5 */
    c->r[0] = rd32((c->r[5] + 0xfffffff0u));  /* 0040f47e MOV EAX,dword ptr [EBP + -0x10] */
    {   /* 0040f481 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    {   /* 0040f483 CMP dword ptr [EBP + 0xc],0x0 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f487u; recomp_jump(c, 0x40f4d2u); return; }  /* 0040f487 JLE 0x40f4d2 */
    c->eip = 0x40f487u; recomp_jump(c, 0x40f489u); return;
}
void fn_0040f47e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff0u));  /* 0040f47e MOV EAX,dword ptr [EBP + -0x10] */
    {   /* 0040f481 ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    {   /* 0040f483 CMP dword ptr [EBP + 0xc],0x0 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f487u; recomp_jump(c, 0x40f4d2u); return; }  /* 0040f487 JLE 0x40f4d2 */
    c->eip = 0x40f487u; recomp_jump(c, 0x40f489u); return;
}
void fn_0040f489(X86 *RECOMP_CTX c) {
    {   /* 0040f489 ADD EAX,ESI */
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
    c->r[1] = (c->r[3] + 0x8u);  /* 0040f48b LEA ECX,dword ptr [EBX + 0x8] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 0040f48e MOV dword ptr [EBP + -0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040f491 MOV EAX,dword ptr [EBP + 0xc] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[1]));  /* 0040f494 MOV dword ptr [EBP + -0xc],ECX */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0040f497 MOV dword ptr [EBP + -0x18],EAX */
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040f49a MOV EAX,dword ptr [EBP + -0x8] */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0040f49d MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = (uint32_t)(rd16(c->r[0]));  /* 0040f4a0 MOVZX EAX,word ptr [EAX] */
    c->r[1] = (uint32_t)(rd16(c->r[1]));  /* 0040f4a3 MOVZX ECX,word ptr [ECX] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 0040f4a6 IMUL EAX,ECX */
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f4a9 MOV ECX,dword ptr [EBP + -0x4] */
    {   /* 0040f4ac ADD ECX,-0x4 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffcu;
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
    {   /* 0040f4af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b1 PUSH dword ptr [ECX] */
        uint32_t v_ = rd32(c->r[1]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b3 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f4b8u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40f4b8u) return;
    }
    c->eip = 0x40f4b3u; recomp_jump(c, 0x40f4b8u); return;
}
void fn_0040f49a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 0040f49a MOV EAX,dword ptr [EBP + -0x8] */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0040f49d MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = (uint32_t)(rd16(c->r[0]));  /* 0040f4a0 MOVZX EAX,word ptr [EAX] */
    c->r[1] = (uint32_t)(rd16(c->r[1]));  /* 0040f4a3 MOVZX ECX,word ptr [ECX] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 0040f4a6 IMUL EAX,ECX */
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f4a9 MOV ECX,dword ptr [EBP + -0x4] */
    {   /* 0040f4ac ADD ECX,-0x4 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffcu;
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
    {   /* 0040f4af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b1 PUSH dword ptr [ECX] */
        uint32_t v_ = rd32(c->r[1]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4b3 CALL 0x40e784 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f4b8u);
        recomp_call(c, 0x40e784u);
        if (c->eip != 0x40f4b8u) return;
    }
    c->eip = 0x40f4b3u; recomp_jump(c, 0x40f4b8u); return;
}
void fn_0040f4b8(X86 *RECOMP_CTX c) {
    {   /* 0040f4b8 ADD ESP,0xc */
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
    {   /* 0040f4bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f4bdu; recomp_jump(c, 0x40f4c5u); return; }  /* 0040f4bd JE 0x40f4c5 */
    c->eip = 0x40f4bdu; recomp_jump(c, 0x40f4bfu); return;
}
void fn_0040f4bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 0040f4bf MOV EAX,dword ptr [EBP + -0x4] */
    {   /* 0040f4c2 INC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    {   /* 0040f4c5 ADD dword ptr [EBP + -0x8],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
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
    {   /* 0040f4c9 SUB dword ptr [EBP + -0xc],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f4cd DEC dword ptr [EBP + -0x18] */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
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
    if (!c->eflags_zf) { c->eip = 0x40f4d0u; recomp_jump(c, 0x40f49au); return; }  /* 0040f4d0 JNE 0x40f49a */
    c->eip = 0x40f4d0u; recomp_jump(c, 0x40f4d2u); return;
}
void fn_0040f4c5(X86 *RECOMP_CTX c) {
    {   /* 0040f4c5 ADD dword ptr [EBP + -0x8],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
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
    {   /* 0040f4c9 SUB dword ptr [EBP + -0xc],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f4cd DEC dword ptr [EBP + -0x18] */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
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
    if (!c->eflags_zf) { c->eip = 0x40f4d0u; recomp_jump(c, 0x40f49au); return; }  /* 0040f4d0 JNE 0x40f49a */
    c->eip = 0x40f4d0u; recomp_jump(c, 0x40f4d2u); return;
}
void fn_0040f4d2(X86 *RECOMP_CTX c) {
    {   /* 0040f4d2 ADD dword ptr [EBP + -0x4],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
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
    {   /* 0040f4d6 INC dword ptr [EBP + -0x10] */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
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
    {   /* 0040f4d9 DEC dword ptr [EBP + 0xc] */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    {   /* 0040f4dc CMP dword ptr [EBP + 0xc],0x0 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40f4e0u; recomp_jump(c, 0x40f47eu); return; }  /* 0040f4e0 JG 0x40f47e */
    c->eip = 0x40f4e0u; recomp_jump(c, 0x40f4e2u); return;
}
void fn_0040f4e2(X86 *RECOMP_CTX c) {
    {   /* 0040f4e2 ADD dword ptr [EBP + 0x8],0xc002 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0xc002u;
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
    {   /* 0040f4e9 CMP word ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f4eeu; recomp_jump(c, 0x40f515u); return; }  /* 0040f4ee JLE 0x40f515 */
    c->eip = 0x40f4eeu; recomp_jump(c, 0x40f4f0u); return;
}
void fn_0040f4f0(X86 *RECOMP_CTX c) {
    {   /* 0040f4f0 TEST byte ptr [EBP + -0x19],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xffffffe7u)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f4f4u; recomp_jump(c, 0x40f50eu); return; }  /* 0040f4f4 JNE 0x40f50e */
    c->eip = 0x40f4f4u; recomp_jump(c, 0x40f4f6u); return;
}
void fn_0040f4f6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffdcu);  /* 0040f4f6 LEA EAX,dword ptr [EBP + -0x24] */
    {   /* 0040f4f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f4fa CALL 0x40e803 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f4ffu);
        recomp_call(c, 0x40e803u);
        if (c->eip != 0x40f4ffu) return;
    }
    c->eip = 0x40f4fau; recomp_jump(c, 0x40f4ffu); return;
}
void fn_0040f4ff(X86 *RECOMP_CTX c) {
    {   /* 0040f4ff ADD dword ptr [EBP + 0x8],0xffff */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffu;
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
    {   /* 0040f506 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f507 CMP word ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40f50cu; recomp_jump(c, 0x40f4f0u); return; }  /* 0040f50c JG 0x40f4f0 */
    c->eip = 0x40f50cu; recomp_jump(c, 0x40f50eu); return;
}
void fn_0040f50e(X86 *RECOMP_CTX c) {
    {   /* 0040f50e CMP word ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40f513u; recomp_jump(c, 0x40f54eu); return; }  /* 0040f513 JG 0x40f54e */
    c->eip = 0x40f513u; recomp_jump(c, 0x40f515u); return;
}
void fn_0040f515(X86 *RECOMP_CTX c) {
    {   /* 0040f515 ADD dword ptr [EBP + 0x8],0xffff */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffu;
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
    {   /* 0040f51c CMP word ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f521u; recomp_jump(c, 0x40f54eu); return; }  /* 0040f521 JGE 0x40f54e */
    c->eip = 0x40f521u; recomp_jump(c, 0x40f523u); return;
}
void fn_0040f523(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[5] + 0x8u)));  /* 0040f523 MOVSX EAX,word ptr [EBP + 0x8] */
    {   /* 0040f527 NEG EAX */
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
    {   /* 0040f529 ADD dword ptr [EBP + 0x8],EAX */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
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
    c->r[3] = c->r[0];  /* 0040f52c MOV EBX,EAX */
    {   /* 0040f52e TEST byte ptr [EBP + -0x24],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0xffffffdcu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f532u; recomp_jump(c, 0x40f537u); return; }  /* 0040f532 JE 0x40f537 */
    c->eip = 0x40f532u; recomp_jump(c, 0x40f534u); return;
}
void fn_0040f52e(X86 *RECOMP_CTX c) {
    {   /* 0040f52e TEST byte ptr [EBP + -0x24],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0xffffffdcu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f532u; recomp_jump(c, 0x40f537u); return; }  /* 0040f532 JE 0x40f537 */
    c->eip = 0x40f532u; recomp_jump(c, 0x40f534u); return;
}
void fn_0040f534(X86 *RECOMP_CTX c) {
    {   /* 0040f534 INC dword ptr [EBP + -0x14] */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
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
    c->r[0] = (c->r[5] + 0xffffffdcu);  /* 0040f537 LEA EAX,dword ptr [EBP + -0x24] */
    {   /* 0040f53a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f53b CALL 0x40e831 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f540u);
        recomp_call(c, 0x40e831u);
        if (c->eip != 0x40f540u) return;
    }
    c->eip = 0x40f53bu; recomp_jump(c, 0x40f540u); return;
}
void fn_0040f537(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffdcu);  /* 0040f537 LEA EAX,dword ptr [EBP + -0x24] */
    {   /* 0040f53a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f53b CALL 0x40e831 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f540u);
        recomp_call(c, 0x40e831u);
        if (c->eip != 0x40f540u) return;
    }
    c->eip = 0x40f53bu; recomp_jump(c, 0x40f540u); return;
}
void fn_0040f540(X86 *RECOMP_CTX c) {
    {   /* 0040f540 DEC EBX */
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
    {   /* 0040f541 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40f542u; recomp_jump(c, 0x40f52eu); return; }  /* 0040f542 JNE 0x40f52e */
    c->eip = 0x40f542u; recomp_jump(c, 0x40f544u); return;
}
void fn_0040f544(X86 *RECOMP_CTX c) {
    {   /* 0040f544 CMP dword ptr [EBP + -0x14],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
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
    if (c->eflags_zf) { c->eip = 0x40f548u; recomp_jump(c, 0x40f54eu); return; }  /* 0040f548 JE 0x40f54e */
    c->eip = 0x40f548u; recomp_jump(c, 0x40f54au); return;
}
void fn_0040f54a(X86 *RECOMP_CTX c) {
    {   /* 0040f54a OR byte ptr [EBP + -0x24],0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f54e CMP word ptr [EBP + -0x24],0x8000 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd16(ad_), b_ = 0x8000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40f554u; recomp_jump(c, 0x40f565u); return; }  /* 0040f554 JA 0x40f565 */
    c->eip = 0x40f554u; recomp_jump(c, 0x40f556u); return;
}
void fn_0040f54e(X86 *RECOMP_CTX c) {
    {   /* 0040f54e CMP word ptr [EBP + -0x24],0x8000 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t a_ = rd16(ad_), b_ = 0x8000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x40f554u; recomp_jump(c, 0x40f565u); return; }  /* 0040f554 JA 0x40f565 */
    c->eip = 0x40f554u; recomp_jump(c, 0x40f556u); return;
}
void fn_0040f556(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 0040f556 MOV EAX,dword ptr [EBP + -0x24] */
    {   /* 0040f559 AND EAX,0x1ffff */
        uint32_t r_ = (c->r[0] & 0x1ffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f55e CMP EAX,0x18000 */
        uint32_t a_ = c->r[0], b_ = 0x18000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f563u; recomp_jump(c, 0x40f59au); return; }  /* 0040f563 JNE 0x40f59a */
    c->eip = 0x40f563u; recomp_jump(c, 0x40f565u); return;
}
void fn_0040f565(X86 *RECOMP_CTX c) {
    {   /* 0040f565 CMP dword ptr [EBP + -0x22],-0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffdeu);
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
    if (!c->eflags_zf) { c->eip = 0x40f569u; recomp_jump(c, 0x40f597u); return; }  /* 0040f569 JNE 0x40f597 */
    c->eip = 0x40f569u; recomp_jump(c, 0x40f56bu); return;
}
void fn_0040f56b(X86 *RECOMP_CTX c) {
    {   /* 0040f56b AND dword ptr [EBP + -0x22],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffdeu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f56f CMP dword ptr [EBP + -0x1e],-0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffe2u);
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
    if (!c->eflags_zf) { c->eip = 0x40f573u; recomp_jump(c, 0x40f592u); return; }  /* 0040f573 JNE 0x40f592 */
    c->eip = 0x40f573u; recomp_jump(c, 0x40f575u); return;
}
void fn_0040f575(X86 *RECOMP_CTX c) {
    {   /* 0040f575 AND dword ptr [EBP + -0x1e],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe2u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f579 CMP word ptr [EBP + -0x1a],0xffff */
        uint32_t ad_ = (c->r[5] + 0xffffffe6u);
        uint32_t a_ = rd16(ad_), b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f57fu; recomp_jump(c, 0x40f58cu); return; }  /* 0040f57f JNE 0x40f58c */
    c->eip = 0x40f57fu; recomp_jump(c, 0x40f581u); return;
}
void fn_0040f581(X86 *RECOMP_CTX c) {
    {   /* 0040f581 INC dword ptr [EBP + 0x8] */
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
    wr16((c->r[5] + 0xffffffe6u), (uint16_t)(0x8000u));  /* 0040f584 MOV word ptr [EBP + -0x1a],0x8000 */
    c->eip = 0x40f58au; recomp_jump(c, 0x40f59au); return;  /* 0040f58a JMP 0x40f59a */
}
void fn_0040f58c(X86 *RECOMP_CTX c) {
    {   /* 0040f58c INC word ptr [EBP + -0x1a] */
        uint32_t ad_ = (c->r[5] + 0xffffffe6u);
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
    c->eip = 0x40f590u; recomp_jump(c, 0x40f59au); return;  /* 0040f590 JMP 0x40f59a */
}
void fn_0040f592(X86 *RECOMP_CTX c) {
    {   /* 0040f592 INC dword ptr [EBP + -0x1e] */
        uint32_t ad_ = (c->r[5] + 0xffffffe2u);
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
    c->eip = 0x40f595u; recomp_jump(c, 0x40f59au); return;  /* 0040f595 JMP 0x40f59a */
}
void fn_0040f597(X86 *RECOMP_CTX c) {
    {   /* 0040f597 INC dword ptr [EBP + -0x22] */
        uint32_t ad_ = (c->r[5] + 0xffffffdeu);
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040f59a MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040f59d CMP AX,0x7fff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x7fffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f5a1u; recomp_jump(c, 0x40f5beu); return; }  /* 0040f5a1 JAE 0x40f5be */
    c->eip = 0x40f5a1u; recomp_jump(c, 0x40f5a3u); return;
}
void fn_0040f59a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040f59a MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0040f59d CMP AX,0x7fff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x7fffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f5a1u; recomp_jump(c, 0x40f5beu); return; }  /* 0040f5a1 JAE 0x40f5be */
    c->eip = 0x40f5a1u; recomp_jump(c, 0x40f5a3u); return;
}
void fn_0040f5a3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + 0xffffffdeu))) & 0xffffu);  /* 0040f5a3 MOV CX,word ptr [EBP + -0x22] */
    {   /* 0040f5a7 OR EAX,EDI */
        uint32_t r_ = (c->r[0] | c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[1]));  /* 0040f5a9 MOV word ptr [ESI],CX */
    c->r[1] = rd32((c->r[5] + 0xffffffe0u));  /* 0040f5ac MOV ECX,dword ptr [EBP + -0x20] */
    wr32((c->r[6] + 0x2u), (uint32_t)(c->r[1]));  /* 0040f5af MOV dword ptr [ESI + 0x2],ECX */
    c->r[1] = rd32((c->r[5] + 0xffffffe4u));  /* 0040f5b2 MOV ECX,dword ptr [EBP + -0x1c] */
    wr32((c->r[6] + 0x6u), (uint32_t)(c->r[1]));  /* 0040f5b5 MOV dword ptr [ESI + 0x6],ECX */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0040f5b8 MOV word ptr [ESI + 0xa],AX */
    c->eip = 0x40f5bcu; recomp_jump(c, 0x40f5d9u); return;  /* 0040f5bc JMP 0x40f5d9 */
}
void fn_0040f5b8(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0040f5b8 MOV word ptr [ESI + 0xa],AX */
    c->eip = 0x40f5bcu; recomp_jump(c, 0x40f5d9u); return;  /* 0040f5bc JMP 0x40f5d9 */
}
void fn_0040f5be(X86 *RECOMP_CTX c) {
    {   /* 0040f5be NEG DI */
        uint32_t b_ = (uint16_t)c->r[7], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[7] = (c->r[7] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5c1 SBB EDI,EDI */
        uint32_t a_ = c->r[7], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5c3 AND dword ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5c7 AND EDI,0x80000000 */
        uint32_t r_ = (c->r[7] & 0x80000000u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5cd ADD EDI,0x7fff8000 */
        uint32_t a_ = c->r[7], b_ = 0x7fff8000u;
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
    {   /* 0040f5d3 AND dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0040f5d6 MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0040f5d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f5da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f5db POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f5dc LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f5dd RET */
}
void fn_0040f5d9(X86 *RECOMP_CTX c) {
    {   /* 0040f5d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f5da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f5db POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f5dc LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f5dd RET */
}
void fn_0040f5de(X86 *RECOMP_CTX c) {
    {   /* 0040f5de PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f5df MOV EBP,ESP */
    {   /* 0040f5e1 SUB ESP,0xc */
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
    {   /* 0040f5e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x416e00u;  /* 0040f5e5 MOV EBX,0x416e00 */
    {   /* 0040f5ea XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f5ec SUB EBX,0x60 */
        uint32_t a_ = c->r[3], b_ = 0x60u;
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
    {   /* 0040f5ef CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f5f2u; recomp_jump(c, 0x40f657u); return; }  /* 0040f5f2 JE 0x40f657 */
    c->eip = 0x40f5f2u; recomp_jump(c, 0x40f5f4u); return;
}
void fn_0040f5f4(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f5f4u; recomp_jump(c, 0x40f606u); return; }  /* 0040f5f4 JGE 0x40f606 */
    c->eip = 0x40f5f4u; recomp_jump(c, 0x40f5f6u); return;
}
void fn_0040f5f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040f5f6 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[3] = 0x416f60u;  /* 0040f5f9 MOV EBX,0x416f60 */
    {   /* 0040f5fe NEG EAX */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040f600 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0040f603 SUB EBX,0x60 */
        uint32_t a_ = c->r[3], b_ = 0x60u;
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
    {   /* 0040f606 CMP dword ptr [EBP + 0x10],ECX */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f609u; recomp_jump(c, 0x40f611u); return; }  /* 0040f609 JNE 0x40f611 */
    c->eip = 0x40f609u; recomp_jump(c, 0x40f60bu); return;
}
void fn_0040f606(X86 *RECOMP_CTX c) {
    {   /* 0040f606 CMP dword ptr [EBP + 0x10],ECX */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f609u; recomp_jump(c, 0x40f611u); return; }  /* 0040f609 JNE 0x40f611 */
    c->eip = 0x40f609u; recomp_jump(c, 0x40f60bu); return;
}
void fn_0040f60b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040f60b MOV EAX,dword ptr [EBP + 0x8] */
    wr16(c->r[0], (uint16_t)((uint16_t)c->r[1]));  /* 0040f60e MOV word ptr [EAX],CX */
    {   /* 0040f611 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f614u; recomp_jump(c, 0x40f657u); return; }  /* 0040f614 JE 0x40f657 */
    c->eip = 0x40f614u; recomp_jump(c, 0x40f616u); return;
}
void fn_0040f611(X86 *RECOMP_CTX c) {
    {   /* 0040f611 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f614u; recomp_jump(c, 0x40f657u); return; }  /* 0040f614 JE 0x40f657 */
    c->eip = 0x40f614u; recomp_jump(c, 0x40f616u); return;
}
void fn_0040f616(X86 *RECOMP_CTX c) {
    {   /* 0040f616 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f617 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040f618 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040f61b ADD EBX,0x54 */
        uint32_t a_ = c->r[3], b_ = 0x54u;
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
    {   /* 0040f61e SAR dword ptr [EBP + 0xc],0x3 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        wr32(ad_, (uint32_t)(sar32_f(c, rd32(ad_), 0x3u)));
    }
    {   /* 0040f622 AND EAX,0x7 */
        uint32_t r_ = (c->r[0] & 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f625 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x40f627u; recomp_jump(c, 0x40f650u); return; }  /* 0040f627 JE 0x40f650 */
    c->eip = 0x40f627u; recomp_jump(c, 0x40f629u); return;
}
void fn_0040f618(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040f618 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040f61b ADD EBX,0x54 */
        uint32_t a_ = c->r[3], b_ = 0x54u;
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
    {   /* 0040f61e SAR dword ptr [EBP + 0xc],0x3 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        wr32(ad_, (uint32_t)(sar32_f(c, rd32(ad_), 0x3u)));
    }
    {   /* 0040f622 AND EAX,0x7 */
        uint32_t r_ = (c->r[0] & 0x7u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f625 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x40f627u; recomp_jump(c, 0x40f650u); return; }  /* 0040f627 JE 0x40f650 */
    c->eip = 0x40f627u; recomp_jump(c, 0x40f629u); return;
}
void fn_0040f629(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0040f629 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 0040f62c CMP word ptr [EBX + EAX*0x4],0x8000 */
        uint32_t ad_ = (c->r[3] + c->r[0] * 4u);
        uint32_t a_ = rd16(ad_), b_ = 0x8000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[3] + c->r[0] * 4u);  /* 0040f632 LEA ESI,dword ptr [EBX + EAX*0x4] */
    if (c->eflags_cf) { c->eip = 0x40f635u; recomp_jump(c, 0x40f643u); return; }  /* 0040f635 JB 0x40f643 */
    c->eip = 0x40f635u; recomp_jump(c, 0x40f637u); return;
}
void fn_0040f637(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[5] + 0xfffffff4u);  /* 0040f637 LEA EDI,dword ptr [EBP + -0xc] */
    movsd(c);  /* 0040f63a MOVSD */
    movsd(c);  /* 0040f63b MOVSD */
    movsd(c);  /* 0040f63c MOVSD */
    {   /* 0040f63d DEC dword ptr [EBP + -0xa] */
        uint32_t ad_ = (c->r[5] + 0xfffffff6u);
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
    c->r[6] = (c->r[5] + 0xfffffff4u);  /* 0040f640 LEA ESI,dword ptr [EBP + -0xc] */
    {   /* 0040f643 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f644 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f647 CALL 0x40f3be */
        c->r[4] -= 4; wr32(c->r[4], 0x40f64cu);
        recomp_call(c, 0x40f3beu);
        if (c->eip != 0x40f64cu) return;
    }
    c->eip = 0x40f647u; recomp_jump(c, 0x40f64cu); return;
}
void fn_0040f643(X86 *RECOMP_CTX c) {
    {   /* 0040f643 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f644 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f647 CALL 0x40f3be */
        c->r[4] -= 4; wr32(c->r[4], 0x40f64cu);
        recomp_call(c, 0x40f3beu);
        if (c->eip != 0x40f64cu) return;
    }
    c->eip = 0x40f647u; recomp_jump(c, 0x40f64cu); return;
}
void fn_0040f64c(X86 *RECOMP_CTX c) {
    {   /* 0040f64c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f64d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f64e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f650 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f653u; recomp_jump(c, 0x40f618u); return; }  /* 0040f653 JNE 0x40f618 */
    c->eip = 0x40f653u; recomp_jump(c, 0x40f655u); return;
}
void fn_0040f650(X86 *RECOMP_CTX c) {
    {   /* 0040f650 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f653u; recomp_jump(c, 0x40f618u); return; }  /* 0040f653 JNE 0x40f618 */
    c->eip = 0x40f653u; recomp_jump(c, 0x40f655u); return;
}
void fn_0040f655(X86 *RECOMP_CTX c) {
    {   /* 0040f655 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f656 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f657 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f658 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f659 RET */
}
void fn_0040f657(X86 *RECOMP_CTX c) {
    {   /* 0040f657 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f658 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f659 RET */
}
void fn_0040fd10(X86 *RECOMP_CTX c) {
L_0040fd10: ;
    {   /* 0040fd10 JMP dword ptr [0x4110ac] */
        uint32_t t_ = rd32(0x4110acu);
        if (t_ >= 0x40fd10u && t_ < 0x40fd16u) {
        switch (t_) {
        case 0x40fd10u: RECOMP_BACKEDGE(c); goto L_0040fd10;
        default: break;
        }
        }
        c->eip = 0x40fd10u; recomp_jump(c, t_); return;
    }
}
void fn_0040fd28(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412960u;  /* 0040fd28 MOV EAX,0x412960 */
    c->eip = 0x40fd2du; recomp_jump(c, 0x4061bau); return;  /* 0040fd2d JMP 0x4061ba */
}
void fn_0040fd7a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412988u;  /* 0040fd7a MOV EAX,0x412988 */
    c->eip = 0x40fd7fu; recomp_jump(c, 0x4061bau); return;  /* 0040fd7f JMP 0x4061ba */
}
void fn_0040fd98(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4129d0u;  /* 0040fd98 MOV EAX,0x4129d0 */
    c->eip = 0x40fd9du; recomp_jump(c, 0x4061bau); return;  /* 0040fd9d JMP 0x4061ba */
}
void fn_0040fdb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4129f8u;  /* 0040fdb8 MOV EAX,0x4129f8 */
    c->eip = 0x40fdbdu; recomp_jump(c, 0x4061bau); return;  /* 0040fdbd JMP 0x4061ba */
}
void fn_0040fdd8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412a20u;  /* 0040fdd8 MOV EAX,0x412a20 */
    c->eip = 0x40fdddu; recomp_jump(c, 0x4061bau); return;  /* 0040fddd JMP 0x4061ba */
}
void fn_0040fdf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412a48u;  /* 0040fdf8 MOV EAX,0x412a48 */
    c->eip = 0x40fdfdu; recomp_jump(c, 0x4061bau); return;  /* 0040fdfd JMP 0x4061ba */
}
void fn_0040fe18(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412a70u;  /* 0040fe18 MOV EAX,0x412a70 */
    c->eip = 0x40fe1du; recomp_jump(c, 0x4061bau); return;  /* 0040fe1d JMP 0x4061ba */
}
void fn_0040fe38(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412a98u;  /* 0040fe38 MOV EAX,0x412a98 */
    c->eip = 0x40fe3du; recomp_jump(c, 0x4061bau); return;  /* 0040fe3d JMP 0x4061ba */
}
void fn_0040fe58(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412ac0u;  /* 0040fe58 MOV EAX,0x412ac0 */
    c->eip = 0x40fe5du; recomp_jump(c, 0x4061bau); return;  /* 0040fe5d JMP 0x4061ba */
}
void fn_0040fe83(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412ae8u;  /* 0040fe83 MOV EAX,0x412ae8 */
    c->eip = 0x40fe88u; recomp_jump(c, 0x4061bau); return;  /* 0040fe88 JMP 0x4061ba */
}
void fn_0040fe9b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412b18u;  /* 0040fe9b MOV EAX,0x412b18 */
    c->eip = 0x40fea0u; recomp_jump(c, 0x4061bau); return;  /* 0040fea0 JMP 0x4061ba */
}
void fn_0040fed1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412b40u;  /* 0040fed1 MOV EAX,0x412b40 */
    c->eip = 0x40fed6u; recomp_jump(c, 0x4061bau); return;  /* 0040fed6 JMP 0x4061ba */
}
void fn_0040ff01(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412b78u;  /* 0040ff01 MOV EAX,0x412b78 */
    c->eip = 0x40ff06u; recomp_jump(c, 0x4061bau); return;  /* 0040ff06 JMP 0x4061ba */
}
void fn_0040ff26(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412bb0u;  /* 0040ff26 MOV EAX,0x412bb0 */
    c->eip = 0x40ff2bu; recomp_jump(c, 0x4061bau); return;  /* 0040ff2b JMP 0x4061ba */
}
void fn_0040ff51(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412be0u;  /* 0040ff51 MOV EAX,0x412be0 */
    c->eip = 0x40ff56u; recomp_jump(c, 0x4061bau); return;  /* 0040ff56 JMP 0x4061ba */
}
void fn_0040ff80(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412c18u;  /* 0040ff80 MOV EAX,0x412c18 */
    c->eip = 0x40ff85u; recomp_jump(c, 0x4061bau); return;  /* 0040ff85 JMP 0x4061ba */
}
void fn_0040ffb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412c58u;  /* 0040ffb1 MOV EAX,0x412c58 */
    c->eip = 0x40ffb6u; recomp_jump(c, 0x4061bau); return;  /* 0040ffb6 JMP 0x4061ba */
}
void fn_00410006(X86 *RECOMP_CTX c) {
    c->r[0] = 0x412c90u;  /* 00410006 MOV EAX,0x412c90 */
    c->eip = 0x41000bu; recomp_jump(c, 0x4061bau); return;  /* 0041000b JMP 0x4061ba */
}