#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_007d4bb6(X86 *RECOMP_CTX c) {
    {   /* 007d4bb6 CMP dword ptr [EAX + 0x4],ESI */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x7d4bb9u; recomp_jump(c, 0x7d4bafu); return; }  /* 007d4bb9 JNE 0x7d4baf */
    c->eip = 0x7d4bb9u; recomp_jump(c, 0x7d4bbbu); return;
}
void fn_007d4bbb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 007d4bbb LEA ECX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = (c->r[2] + c->r[1] * 4u);  /* 007d4bbe LEA ECX,dword ptr [EDX + ECX*0x4] */
    {   /* 007d4bc1 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x7d4bc3u; recomp_jump(c, 0x7d4bcau); return; }  /* 007d4bc3 JAE 0x7d4bca */
    c->eip = 0x7d4bc3u; recomp_jump(c, 0x7d4bc5u); return;
}
void fn_007d4bc5(X86 *RECOMP_CTX c) {
    {   /* 007d4bc5 CMP dword ptr [EAX + 0x4],ESI */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x7d4bc8u; recomp_jump(c, 0x7d4bccu); return; }  /* 007d4bc8 JE 0x7d4bcc */
    c->eip = 0x7d4bc8u; recomp_jump(c, 0x7d4bcau); return;
}
void fn_007d4bca(X86 *RECOMP_CTX c) {
    {   /* 007d4bca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d4bcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007d4bcd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007d4bce RET */
}
void fn_007d4bcc(X86 *RECOMP_CTX c) {
    {   /* 007d4bcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007d4bcd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007d4bce RET */
}
void fn_007d5433(X86 *RECOMP_CTX c) {
    {   /* 007d5433 PUSH dword ptr [ESP + 0xc] */
        uint32_t v_ = rd32((c->r[4] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d5437 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d5439 PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d543d PUSH dword ptr [ESP + 0x10] */
        uint32_t v_ = rd32((c->r[4] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d5441 CALL 0x7d544a */
        c->r[4] -= 4; wr32(c->r[4], 0x7d5446u);
        recomp_call(c, 0x7d544au);
        if (c->eip != 0x7d5446u) return;
    }
    c->eip = 0x7d5441u; recomp_jump(c, 0x7d5446u); return;
}
void fn_007d5446(X86 *RECOMP_CTX c) {
    {   /* 007d5446 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007d5449 RET */
}
void fn_007d9f66(X86 *RECOMP_CTX c) {
    {   /* 007d9f66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 007d9f67 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 007d9f6b MOV EAX,dword ptr [ESI] */
    {   /* 007d9f6d CMP dword ptr [EAX],0xe06d7363 */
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
    if (!c->eflags_zf) { c->eip = 0x7d9f73u; recomp_jump(c, 0x7d9f89u); return; }  /* 007d9f73 JNE 0x7d9f89 */
    c->eip = 0x7d9f73u; recomp_jump(c, 0x7d9f75u); return;
}
void fn_007d9f75(X86 *RECOMP_CTX c) {
    {   /* 007d9f75 CMP dword ptr [EAX + 0x10],0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x7d9f79u; recomp_jump(c, 0x7d9f89u); return; }  /* 007d9f79 JNE 0x7d9f89 */
    c->eip = 0x7d9f79u; recomp_jump(c, 0x7d9f7bu); return;
}
void fn_007d9f7b(X86 *RECOMP_CTX c) {
    {   /* 007d9f7b CMP dword ptr [EAX + 0x14],0x19930520 */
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
    if (!c->eflags_zf) { c->eip = 0x7d9f82u; recomp_jump(c, 0x7d9f89u); return; }  /* 007d9f82 JNE 0x7d9f89 */
    c->eip = 0x7d9f82u; recomp_jump(c, 0x7d9f84u); return;
}
void fn_007d9f84(X86 *RECOMP_CTX c) {
    c->eip = 0x7d9f84u; recomp_jump(c, 0x7dc1c2u); return;  /* 007d9f84 JMP 0x7dc1c2 */
}
void fn_007d9f89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb7856cu);  /* 007d9f89 MOV EAX,dword ptr [0xb7856c] */
    {   /* 007d9f8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7d9f90u; recomp_jump(c, 0x7d9fa6u); return; }  /* 007d9f90 JE 0x7d9fa6 */
    c->eip = 0x7d9f90u; recomp_jump(c, 0x7d9f92u); return;
}
void fn_007d9f92(X86 *RECOMP_CTX c) {
    {   /* 007d9f92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d9f93 CALL 0x7dc1aa */
        c->r[4] -= 4; wr32(c->r[4], 0x7d9f98u);
        recomp_call(c, 0x7dc1aau);
        if (c->eip != 0x7d9f98u) return;
    }
    c->eip = 0x7d9f93u; recomp_jump(c, 0x7d9f98u); return;
}
void fn_007d9f98(X86 *RECOMP_CTX c) {
    {   /* 007d9f98 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d9f9a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x7d9f9bu; recomp_jump(c, 0x7d9fa6u); return; }  /* 007d9f9b JE 0x7d9fa6 */
    c->eip = 0x7d9f9bu; recomp_jump(c, 0x7d9f9du); return;
}
void fn_007d9f9d(X86 *RECOMP_CTX c) {
    {   /* 007d9f9d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007d9f9e CALL dword ptr [0xb7856c] */
        uint32_t t_ = rd32(0xb7856cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7d9fa4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7d9fa4u) return;
    }
    c->eip = 0x7d9f9eu; recomp_jump(c, 0x7d9fa4u); return;
}
void fn_007d9fa4(X86 *RECOMP_CTX c) {
    c->eip = 0x7d9fa4u; recomp_jump(c, 0x7d9fa8u); return;  /* 007d9fa4 JMP 0x7d9fa8 */
}
void fn_007d9fa6(X86 *RECOMP_CTX c) {
    {   /* 007d9fa6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007d9fa8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007d9fa9 RET 0x4 */
}
void fn_007d9fa8(X86 *RECOMP_CTX c) {
    {   /* 007d9fa8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007d9fa9 RET 0x4 */
}
void fn_007dc1aa(X86 *RECOMP_CTX c) {
    {   /* 007dc1aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007dc1ae PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1b2 CALL dword ptr [0x7e11b4] */
        uint32_t t_ = rd32(0x7e11b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x7dc1b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dc1b8u) return;
    }
    c->eip = 0x7dc1b2u; recomp_jump(c, 0x7dc1b8u); return;
}
void fn_007dc1b8(X86 *RECOMP_CTX c) {
    {   /* 007dc1b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dc1bau; recomp_jump(c, 0x7dc1beu); return; }  /* 007dc1ba JE 0x7dc1be */
    c->eip = 0x7dc1bau; recomp_jump(c, 0x7dc1bcu); return;
}
void fn_007dc1bc(X86 *RECOMP_CTX c) {
    {   /* 007dc1bc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 007dc1be MOV EAX,ESI */
    {   /* 007dc1c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dc1c1 RET */
}
void fn_007dc1be(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007dc1be MOV EAX,ESI */
    {   /* 007dc1c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dc1c1 RET */
}
void fn_007dc1c2(X86 *RECOMP_CTX c) {
    {   /* 007dc1c2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007dc1c3 MOV EBP,ESP */
    {   /* 007dc1c5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1c7 PUSH 0x7fa448 */
        uint32_t v_ = 0x7fa448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1cc PUSH 0x7cc1d4 */
        uint32_t v_ = 0x7cc1d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007dc1d1 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007dc1d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007dc1d8 MOV dword ptr FS:[0x0],ESP */
    {   /* 007dc1df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc1e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 007dc1e4 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 007dc1e7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 007dc1e9 MOV dword ptr [EBP + -0x4],ESI */
    {   /* 007dc1ec CALL 0x7d140b */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc1f1u);
        recomp_call(c, 0x7d140bu);
        if (c->eip != 0x7dc1f1u) return;
    }
    c->eip = 0x7dc1ecu; recomp_jump(c, 0x7dc1f1u); return;
}
void fn_007dc1f1(X86 *RECOMP_CTX c) {
    {   /* 007dc1f1 CMP dword ptr [EAX + 0x60],ESI */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    if (c->eflags_zf) { c->eip = 0x7dc1f4u; recomp_jump(c, 0x7dc215u); return; }  /* 007dc1f4 JE 0x7dc215 */
    c->eip = 0x7dc1f4u; recomp_jump(c, 0x7dc1f6u); return;
}
void fn_007dc1f6(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 007dc1f6 MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 007dc1fd CALL 0x7d140b */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc202u);
        recomp_call(c, 0x7d140bu);
        if (c->eip != 0x7dc202u) return;
    }
    c->eip = 0x7dc1fdu; recomp_jump(c, 0x7dc202u); return;
}
void fn_007dc202(X86 *RECOMP_CTX c) {
    {   /* 007dc202 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x7dc205u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dc205u) return;
    }
    c->eip = 0x7dc202u; recomp_jump(c, 0x7dc205u); return;
}
void fn_007dc205(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 007dc205 MOV dword ptr [EBP + -0x4],ESI */
    c->eip = 0x7dc208u; recomp_jump(c, 0x7dc215u); return;  /* 007dc208 JMP 0x7dc215 */
}
void fn_007dc215(X86 *RECOMP_CTX c) {
    {   /* 007dc215 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dc219 CALL 0x7dc21e */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc21eu);
        recomp_call(c, 0x7dc21eu);
        if (c->eip != 0x7dc21eu) return;
    }
    c->eip = 0x7dc219u; recomp_jump(c, 0x7dc21eu); return;
}
void fn_007dc21e(X86 *RECOMP_CTX c) {
    c->eip = 0x7dc21eu; recomp_jump(c, 0x7dc6fau); return;  /* 007dc21e JMP 0x7dc6fa */
}
void fn_007dc6fa(X86 *RECOMP_CTX c) {
    {   /* 007dc6fa PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc6fc CALL 0x7d5f31 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc701u);
        recomp_call(c, 0x7d5f31u);
        if (c->eip != 0x7dc701u) return;
    }
    c->eip = 0x7dc6fcu; recomp_jump(c, 0x7dc701u); return;
}
void fn_007dc701(X86 *RECOMP_CTX c) {
    {   /* 007dc701 PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc703 CALL 0x7d4a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc708u);
        recomp_call(c, 0x7d4a10u);
        if (c->eip != 0x7dc708u) return;
    }
    c->eip = 0x7dc703u; recomp_jump(c, 0x7dc708u); return;
}
void fn_007dc708(X86 *RECOMP_CTX c) {
    {   /* 007dc708 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dc709 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dc70a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc70c CALL 0x7cbded */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc711u);
        recomp_call(c, 0x7cbdedu);
        if (c->eip != 0x7dc711u) return;
    }
    c->eip = 0x7dc70cu; recomp_jump(c, 0x7dc711u); return;
}
void fn_007dc711(X86 *RECOMP_CTX c) {
    recomp_int(c, 3u);  /* 007dc711 INT3 */
    recomp_int(c, 3u);  /* 007dc712 INT3 */
    recomp_int(c, 3u);  /* 007dc713 INT3 */
    recomp_int(c, 3u);  /* 007dc714 INT3 */
    recomp_int(c, 3u);  /* 007dc715 INT3 */
    recomp_int(c, 3u);  /* 007dc716 INT3 */
    recomp_int(c, 3u);  /* 007dc717 INT3 */
    recomp_int(c, 3u);  /* 007dc718 INT3 */
    recomp_int(c, 3u);  /* 007dc719 INT3 */
    recomp_int(c, 3u);  /* 007dc71a INT3 */
    recomp_int(c, 3u);  /* 007dc71b INT3 */
    recomp_int(c, 3u);  /* 007dc71c INT3 */
    recomp_int(c, 3u);  /* 007dc71d INT3 */
    recomp_int(c, 3u);  /* 007dc71e INT3 */
    recomp_int(c, 3u);  /* 007dc71f INT3 */
    {   /* 007dc720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc722 PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dc726 CALL 0x7dcd9c */
        c->r[4] -= 4; wr32(c->r[4], 0x7dc72bu);
        recomp_call(c, 0x7dcd9cu);
        if (c->eip != 0x7dc72bu) return;
    }
    c->eip = 0x7dc726u; recomp_jump(c, 0x7dc72bu); return;
}
void fn_007dce7a(X86 *RECOMP_CTX c) {
L_007dce7a: ;
    {   /* 007dce7a JMP dword ptr [0x7e1268] */
        uint32_t t_ = rd32(0x7e1268u);
        if (t_ >= 0x7dce7au && t_ < 0x7dce80u) {
        switch (t_) {
        case 0x7dce7au: RECOMP_BACKEDGE(c); goto L_007dce7a;
        default: break;
        }
        }
        c->eip = 0x7dce7au; recomp_jump(c, t_); return;
    }
}
void fn_007dd1d7(X86 *RECOMP_CTX c) {
    {   /* 007dd1d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd1d8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd1da CALL 0x7cd9f5 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd1dfu);
        recomp_call(c, 0x7cd9f5u);
        if (c->eip != 0x7dd1dfu) return;
    }
    c->eip = 0x7dd1dau; recomp_jump(c, 0x7dd1dfu); return;
}
void fn_007dd1df(X86 *RECOMP_CTX c) {
    {   /* 007dd1df CALL 0x7dd20f */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd1e4u);
        recomp_call(c, 0x7dd20fu);
        if (c->eip != 0x7dd1e4u) return;
    }
    c->eip = 0x7dd1dfu; recomp_jump(c, 0x7dd1e4u); return;
}
void fn_007dd1e4(X86 *RECOMP_CTX c) {
    {   /* 007dd1e4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 007dd1e6 MOV ESI,EAX */
    {   /* 007dd1e8 CALL 0x7cda56 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd1edu);
        recomp_call(c, 0x7cda56u);
        if (c->eip != 0x7dd1edu) return;
    }
    c->eip = 0x7dd1e8u; recomp_jump(c, 0x7dd1edu); return;
}
void fn_007dd1ed(X86 *RECOMP_CTX c) {
    {   /* 007dd1ed POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = c->r[6];  /* 007dd1ee MOV EAX,ESI */
    {   /* 007dd1f0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dd1f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd1f2 RET */
}
void fn_007dd20f(X86 *RECOMP_CTX c) {
    {   /* 007dd20f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007dd210 MOV EBP,ESP */
    {   /* 007dd212 SUB ESP,0x1c */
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
    c->r[0] = rd32(0x87dd70u);  /* 007dd215 MOV EAX,dword ptr [0x87dd70] */
    {   /* 007dd21a OR ECX,0xffffffff */
        uint32_t r_ = (c->r[1] | 0xffffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd21d CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x7dd21fu; recomp_jump(c, 0x7dd22cu); return; }  /* 007dd21f JE 0x7dd22c */
    c->eip = 0x7dd21fu; recomp_jump(c, 0x7dd221u); return;
}
void fn_007dd221(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 007dd221 MOVZX EAX,AL */
    wr32(0x87dd70u, (uint32_t)(c->r[1]));  /* 007dd224 MOV dword ptr [0x87dd70],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007dd22a LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd22b RET */
}
void fn_007dd22c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x87dd80u);  /* 007dd22c MOV EAX,dword ptr [0x87dd80] */
    {   /* 007dd231 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x7dd233u; recomp_jump(c, 0x7dd239u); return; }  /* 007dd233 JNE 0x7dd239 */
    c->eip = 0x7dd233u; recomp_jump(c, 0x7dd235u); return;
}
void fn_007dd235(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007dd235 MOV EAX,ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007dd237 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd238 RET */
}
void fn_007dd239(X86 *RECOMP_CTX c) {
    {   /* 007dd239 CMP EAX,-0x2 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd23cu; recomp_jump(c, 0x7dd243u); return; }  /* 007dd23c JNE 0x7dd243 */
    c->eip = 0x7dd23cu; recomp_jump(c, 0x7dd23eu); return;
}
void fn_007dd23e(X86 *RECOMP_CTX c) {
    {   /* 007dd23e CALL 0x7de0f1 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd243u);
        recomp_call(c, 0x7de0f1u);
        if (c->eip != 0x7dd243u) return;
    }
    c->eip = 0x7dd23eu; recomp_jump(c, 0x7dd243u); return;
}
void fn_007dd243(X86 *RECOMP_CTX c) {
    {   /* 007dd243 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd244 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffff8u);  /* 007dd245 LEA EAX,dword ptr [EBP + -0x8] */
    {   /* 007dd248 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd249 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd24a PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd250 CALL dword ptr [0x7e1270] */
        uint32_t t_ = rd32(0x7e1270u);
        c->r[4] -= 4; wr32(c->r[4], 0x7dd256u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd256u) return;
    }
    c->eip = 0x7dd250u; recomp_jump(c, 0x7dd256u); return;
}
void fn_007dd256(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x7e126cu);  /* 007dd256 MOV EBX,dword ptr [0x7e126c] */
    {   /* 007dd25c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd25e PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd264 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x7dd266u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd266u) return;
    }
    c->eip = 0x7dd264u; recomp_jump(c, 0x7dd266u); return;
}
void fn_007dd266(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x7e128cu);  /* 007dd266 MOV ESI,dword ptr [0x7e128c] */
    c->r[0] = (c->r[5] + 0xfffffffcu);  /* 007dd26c LEA EAX,dword ptr [EBP + -0x4] */
    {   /* 007dd26f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffe4u);  /* 007dd270 LEA EAX,dword ptr [EBP + -0x1c] */
    {   /* 007dd273 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd275 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd276 PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd27c CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x7dd27eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd27eu) return;
    }
    c->eip = 0x7dd27cu; recomp_jump(c, 0x7dd27eu); return;
}
void fn_007dd27c(X86 *RECOMP_CTX c) {
    {   /* 007dd27c CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x7dd27eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd27eu) return;
    }
    c->eip = 0x7dd27cu; recomp_jump(c, 0x7dd27eu); return;
}
void fn_007dd27e(X86 *RECOMP_CTX c) {
    {   /* 007dd27e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd280u; recomp_jump(c, 0x7dd2cbu); return; }  /* 007dd280 JE 0x7dd2cb */
    c->eip = 0x7dd280u; recomp_jump(c, 0x7dd282u); return;
}
void fn_007dd282(X86 *RECOMP_CTX c) {
    {   /* 007dd282 CMP dword ptr [EBP + -0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7dd286u; recomp_jump(c, 0x7dd2cbu); return; }  /* 007dd286 JE 0x7dd2cb */
    c->eip = 0x7dd286u; recomp_jump(c, 0x7dd288u); return;
}
void fn_007dd288(X86 *RECOMP_CTX c) {
    {   /* 007dd288 CMP word ptr [EBP + -0x1c],0x1 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t a_ = rd16(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd28du; recomp_jump(c, 0x7dd2abu); return; }  /* 007dd28d JNE 0x7dd2ab */
    c->eip = 0x7dd28du; recomp_jump(c, 0x7dd28fu); return;
}
void fn_007dd28f(X86 *RECOMP_CTX c) {
    {   /* 007dd28f CMP dword ptr [EBP + -0x18],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe8u);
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
    if (c->eflags_zf) { c->eip = 0x7dd293u; recomp_jump(c, 0x7dd2abu); return; }  /* 007dd293 JE 0x7dd2ab */
    c->eip = 0x7dd293u; recomp_jump(c, 0x7dd295u); return;
}
void fn_007dd295(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd8((c->r[5] + 0xfffffff2u)));  /* 007dd295 MOVZX EDI,byte ptr [EBP + -0xe] */
    {   /* 007dd299 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd29bu; recomp_jump(c, 0x7dd2ceu); return; }  /* 007dd29b JNE 0x7dd2ce */
    c->eip = 0x7dd29bu; recomp_jump(c, 0x7dd29du); return;
}
void fn_007dd29d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffe8u);  /* 007dd29d LEA EAX,dword ptr [EBP + -0x18] */
    {   /* 007dd2a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2a1 CALL 0x7dd434 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd2a6u);
        recomp_call(c, 0x7dd434u);
        if (c->eip != 0x7dd2a6u) return;
    }
    c->eip = 0x7dd2a1u; recomp_jump(c, 0x7dd2a6u); return;
}
void fn_007dd2a6(X86 *RECOMP_CTX c) {
    {   /* 007dd2a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd2a8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x7dd2a9u; recomp_jump(c, 0x7dd2bdu); return; }  /* 007dd2a9 JNE 0x7dd2bd */
    c->eip = 0x7dd2a9u; recomp_jump(c, 0x7dd2abu); return;
}
void fn_007dd2ab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffffcu);  /* 007dd2ab LEA EAX,dword ptr [EBP + -0x4] */
    {   /* 007dd2ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffe4u);  /* 007dd2af LEA EAX,dword ptr [EBP + -0x1c] */
    {   /* 007dd2b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2b5 PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7dd2bbu; recomp_jump(c, 0x7dd27cu); return;  /* 007dd2bb JMP 0x7dd27c */
}
void fn_007dd2bd(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd8(c->r[0]));  /* 007dd2bd MOVZX EDI,byte ptr [EAX] */
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x1u)));  /* 007dd2c0 MOVZX EAX,byte ptr [EAX + 0x1] */
    wr32(0x87dd70u, (uint32_t)(c->r[0]));  /* 007dd2c4 MOV dword ptr [0x87dd70],EAX */
    c->eip = 0x7dd2c9u; recomp_jump(c, 0x7dd2ceu); return;  /* 007dd2c9 JMP 0x7dd2ce */
}
void fn_007dd2cb(X86 *RECOMP_CTX c) {
    {   /* 007dd2cb OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd2ce PUSH dword ptr [EBP + -0x8] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2d1 PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2d7 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x7dd2d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd2d9u) return;
    }
    c->eip = 0x7dd2d7u; recomp_jump(c, 0x7dd2d9u); return;
}
void fn_007dd2ce(X86 *RECOMP_CTX c) {
    {   /* 007dd2ce PUSH dword ptr [EBP + -0x8] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2d1 PUSH dword ptr [0x87dd80] */
        uint32_t v_ = rd32(0x87dd80u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd2d7 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x7dd2d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd2d9u) return;
    }
    c->eip = 0x7dd2d7u; recomp_jump(c, 0x7dd2d9u); return;
}
void fn_007dd2d9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 007dd2d9 MOV EAX,EDI */
    {   /* 007dd2db POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007dd2dc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007dd2dd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 007dd2de LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd2df RET */
}
void fn_007dd434(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007dd434 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 007dd438 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd439 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[2] + 0xcu));  /* 007dd43a MOV EBX,dword ptr [EDX + 0xc] */
    {   /* 007dd43d TEST BH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[3] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd440u; recomp_jump(c, 0x7dd4a1u); return; }  /* 007dd440 JE 0x7dd4a1 */
    c->eip = 0x7dd440u; recomp_jump(c, 0x7dd442u); return;
}
void fn_007dd442(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[2] + 0x8u))) & 0xffffu);  /* 007dd442 MOV DX,word ptr [EDX + 0x8] */
    {   /* 007dd446 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd448 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = 0x87da30u;  /* 007dd44a MOV ESI,0x87da30 */
    {   /* 007dd44f CMP word ptr [ESI],DX */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd452u; recomp_jump(c, 0x7dd465u); return; }  /* 007dd452 JE 0x7dd465 */
    c->eip = 0x7dd452u; recomp_jump(c, 0x7dd454u); return;
}
void fn_007dd44f(X86 *RECOMP_CTX c) {
    {   /* 007dd44f CMP word ptr [ESI],DX */
        uint32_t ad_ = c->r[6];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd452u; recomp_jump(c, 0x7dd465u); return; }  /* 007dd452 JE 0x7dd465 */
    c->eip = 0x7dd452u; recomp_jump(c, 0x7dd454u); return;
}
void fn_007dd454(X86 *RECOMP_CTX c) {
    {   /* 007dd454 ADD ESI,0xa */
        uint32_t a_ = c->r[6], b_ = 0xau;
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
    {   /* 007dd457 INC ECX */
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
    {   /* 007dd458 CMP ESI,0x87daa8 */
        uint32_t a_ = c->r[6], b_ = 0x87daa8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7dd45eu; recomp_jump(c, 0x7dd44fu); return; }  /* 007dd45e JL 0x7dd44f */
    c->eip = 0x7dd45eu; recomp_jump(c, 0x7dd460u); return;
}
void fn_007dd460(X86 *RECOMP_CTX c) {
    c->eip = 0x7dd460u; recomp_jump(c, 0x7dd4f1u); return;  /* 007dd460 JMP 0x7dd4f1 */
}
void fn_007dd465(X86 *RECOMP_CTX c) {
    {   /* 007dd465 TEST BL,0x3 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x3u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd468u; recomp_jump(c, 0x7dd476u); return; }  /* 007dd468 JE 0x7dd476 */
    c->eip = 0x7dd468u; recomp_jump(c, 0x7dd46au); return;
}
void fn_007dd46a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + c->r[1] * 4u);  /* 007dd46a LEA EAX,dword ptr [ECX + ECX*0x4] */
    c->r[0] = (c->r[0] * 2u + 0x87da38u);  /* 007dd46d LEA EAX,dword ptr [EAX*0x2 + 0x87da38] */
    c->eip = 0x7dd474u; recomp_jump(c, 0x7dd4f1u); return;  /* 007dd474 JMP 0x7dd4f1 */
}
void fn_007dd476(X86 *RECOMP_CTX c) {
    {   /* 007dd476 TEST BL,0xc */
        uint32_t r_ = ((uint8_t)c->r[3] & 0xcu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd479u; recomp_jump(c, 0x7dd487u); return; }  /* 007dd479 JE 0x7dd487 */
    c->eip = 0x7dd479u; recomp_jump(c, 0x7dd47bu); return;
}
void fn_007dd47b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + c->r[1] * 4u);  /* 007dd47b LEA EAX,dword ptr [ECX + ECX*0x4] */
    c->r[0] = (c->r[0] * 2u + 0x87da36u);  /* 007dd47e LEA EAX,dword ptr [EAX*0x2 + 0x87da36] */
    c->eip = 0x7dd485u; recomp_jump(c, 0x7dd4f1u); return;  /* 007dd485 JMP 0x7dd4f1 */
}
void fn_007dd487(X86 *RECOMP_CTX c) {
    {   /* 007dd487 TEST BL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[1] * 4u);  /* 007dd48a LEA EAX,dword ptr [ECX + ECX*0x4] */
    if (c->eflags_zf) { c->eip = 0x7dd48du; recomp_jump(c, 0x7dd498u); return; }  /* 007dd48d JE 0x7dd498 */
    c->eip = 0x7dd48du; recomp_jump(c, 0x7dd48fu); return;
}
void fn_007dd48f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] * 2u + 0x87da34u);  /* 007dd48f LEA EAX,dword ptr [EAX*0x2 + 0x87da34] */
    c->eip = 0x7dd496u; recomp_jump(c, 0x7dd4f1u); return;  /* 007dd496 JMP 0x7dd4f1 */
}
void fn_007dd498(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] * 2u + 0x87da32u);  /* 007dd498 LEA EAX,dword ptr [EAX*0x2 + 0x87da32] */
    c->eip = 0x7dd49fu; recomp_jump(c, 0x7dd4f1u); return;  /* 007dd49f JMP 0x7dd4f1 */
}
void fn_007dd4a1(X86 *RECOMP_CTX c) {
    {   /* 007dd4a1 TEST BL,0x3 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x3u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd4a4u; recomp_jump(c, 0x7dd4b3u); return; }  /* 007dd4a4 JE 0x7dd4b3 */
    c->eip = 0x7dd4a4u; recomp_jump(c, 0x7dd4a6u); return;
}
void fn_007dd4a6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[2] + 0x8u)));  /* 007dd4a6 MOVZX EAX,word ptr [EDX + 0x8] */
    c->r[0] = (c->r[0] * 8u + 0x87daaeu);  /* 007dd4aa LEA EAX,dword ptr [EAX*0x8 + 0x87daae] */
    c->eip = 0x7dd4b1u; recomp_jump(c, 0x7dd4deu); return;  /* 007dd4b1 JMP 0x7dd4de */
}
void fn_007dd4b3(X86 *RECOMP_CTX c) {
    {   /* 007dd4b3 TEST BL,0xc */
        uint32_t r_ = ((uint8_t)c->r[3] & 0xcu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd4b6u; recomp_jump(c, 0x7dd4c5u); return; }  /* 007dd4b6 JE 0x7dd4c5 */
    c->eip = 0x7dd4b6u; recomp_jump(c, 0x7dd4b8u); return;
}
void fn_007dd4b8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[2] + 0x8u)));  /* 007dd4b8 MOVZX EAX,word ptr [EDX + 0x8] */
    c->r[0] = (c->r[0] * 8u + 0x87daacu);  /* 007dd4bc LEA EAX,dword ptr [EAX*0x8 + 0x87daac] */
    c->eip = 0x7dd4c3u; recomp_jump(c, 0x7dd4deu); return;  /* 007dd4c3 JMP 0x7dd4de */
}
void fn_007dd4c5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[2] + 0x8u)));  /* 007dd4c5 MOVZX EAX,word ptr [EDX + 0x8] */
    {   /* 007dd4c9 TEST BL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd4ccu; recomp_jump(c, 0x7dd4d7u); return; }  /* 007dd4cc JE 0x7dd4d7 */
    c->eip = 0x7dd4ccu; recomp_jump(c, 0x7dd4ceu); return;
}
void fn_007dd4ce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] * 8u + 0x87daaau);  /* 007dd4ce LEA EAX,dword ptr [EAX*0x8 + 0x87daaa] */
    c->eip = 0x7dd4d5u; recomp_jump(c, 0x7dd4deu); return;  /* 007dd4d5 JMP 0x7dd4de */
}
void fn_007dd4d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] * 8u + 0x87daa8u);  /* 007dd4d7 LEA EAX,dword ptr [EAX*0x8 + 0x87daa8] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007dd4de MOV CL,byte ptr [EAX] */
    {   /* 007dd4e0 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd4e2u; recomp_jump(c, 0x7dd4e9u); return; }  /* 007dd4e2 JE 0x7dd4e9 */
    c->eip = 0x7dd4e2u; recomp_jump(c, 0x7dd4e4u); return;
}
void fn_007dd4de(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007dd4de MOV CL,byte ptr [EAX] */
    {   /* 007dd4e0 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd4e2u; recomp_jump(c, 0x7dd4e9u); return; }  /* 007dd4e2 JE 0x7dd4e9 */
    c->eip = 0x7dd4e2u; recomp_jump(c, 0x7dd4e4u); return;
}
void fn_007dd4e4(X86 *RECOMP_CTX c) {
    {   /* 007dd4e4 CMP CL,0xe0 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0xe0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd4e7u; recomp_jump(c, 0x7dd4efu); return; }  /* 007dd4e7 JNE 0x7dd4ef */
    c->eip = 0x7dd4e7u; recomp_jump(c, 0x7dd4e9u); return;
}
void fn_007dd4e9(X86 *RECOMP_CTX c) {
    {   /* 007dd4e9 CMP byte ptr [EAX + 0x1],0x0 */
        uint32_t ad_ = (c->r[0] + 0x1u);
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
    if (!c->eflags_zf) { c->eip = 0x7dd4edu; recomp_jump(c, 0x7dd4f1u); return; }  /* 007dd4ed JNE 0x7dd4f1 */
    c->eip = 0x7dd4edu; recomp_jump(c, 0x7dd4efu); return;
}
void fn_007dd4ef(X86 *RECOMP_CTX c) {
    {   /* 007dd4ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd4f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007dd4f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd4f3 RET */
}
void fn_007dd4f1(X86 *RECOMP_CTX c) {
    {   /* 007dd4f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007dd4f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd4f3 RET */
}
void fn_007dd4f4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 007dd4f4 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007dd4f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd4f9 PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd4fd CALL 0x7dd505 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd502u);
        recomp_call(c, 0x7dd505u);
        if (c->eip != 0x7dd502u) return;
    }
    c->eip = 0x7dd4fdu; recomp_jump(c, 0x7dd502u); return;
}
void fn_007dd502(X86 *RECOMP_CTX c) {
    {   /* 007dd502 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dd503 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007dd504 RET */
}
void fn_007dd505(X86 *RECOMP_CTX c) {
    {   /* 007dd505 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007dd506 MOV EBP,ESP */
    {   /* 007dd508 SUB ESP,0x248 */
        uint32_t a_ = c->r[4], b_ = 0x248u;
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007dd50e MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007dd511 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd512 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd513 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007dd514 MOV BL,byte ptr [EAX] */
    {   /* 007dd516 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd518 INC dword ptr [EBP + 0x8] */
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
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[7]));  /* 007dd51b MOV dword ptr [EBP + -0xc],EDI */
    {   /* 007dd51e TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[7]));  /* 007dd520 MOV dword ptr [EBP + -0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x7dd523u; recomp_jump(c, 0x7ddc0au); return; }  /* 007dd523 JE 0x7ddc0a */
    c->eip = 0x7dd523u; recomp_jump(c, 0x7dd529u); return;
}
void fn_007dd529(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 007dd529 MOV ECX,dword ptr [EBP + -0x10] */
    c->r[6] = 0x800u;  /* 007dd52c MOV ESI,0x800 */
    {   /* 007dd531 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd533u; recomp_jump(c, 0x7dd542u); return;  /* 007dd533 JMP 0x7dd542 */
}
void fn_007dd535(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0xffffffd0u));  /* 007dd535 MOV EDI,dword ptr [EBP + -0x30] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 007dd538 MOV ECX,dword ptr [EBP + -0x10] */
    {   /* 007dd53b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = 0x800u;  /* 007dd53d MOV ESI,0x800 */
    {   /* 007dd542 CMP dword ptr [EBP + -0x14],EDX */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7dd545u; recomp_jump(c, 0x7ddc0au); return; }  /* 007dd545 JL 0x7ddc0a */
    c->eip = 0x7dd545u; recomp_jump(c, 0x7dd54bu); return;
}
void fn_007dd542(X86 *RECOMP_CTX c) {
    {   /* 007dd542 CMP dword ptr [EBP + -0x14],EDX */
        uint32_t ad_ = (c->r[5] + 0xffffffecu);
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7dd545u; recomp_jump(c, 0x7ddc0au); return; }  /* 007dd545 JL 0x7ddc0a */
    c->eip = 0x7dd545u; recomp_jump(c, 0x7dd54bu); return;
}
void fn_007dd54b(X86 *RECOMP_CTX c) {
    {   /* 007dd54b CMP BL,0x20 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7dd54eu; recomp_jump(c, 0x7dd563u); return; }  /* 007dd54e JL 0x7dd563 */
    c->eip = 0x7dd54eu; recomp_jump(c, 0x7dd550u); return;
}
void fn_007dd550(X86 *RECOMP_CTX c) {
    {   /* 007dd550 CMP BL,0x78 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x78u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7dd553u; recomp_jump(c, 0x7dd563u); return; }  /* 007dd553 JG 0x7dd563 */
    c->eip = 0x7dd553u; recomp_jump(c, 0x7dd555u); return;
}
void fn_007dd555(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd555 MOVSX EAX,BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x7f97ccu))) & 0xffu);  /* 007dd558 MOV AL,byte ptr [EAX + 0x7f97cc] */
    {   /* 007dd55e AND EAX,0xf */
        uint32_t r_ = (c->r[0] & 0xfu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd561u; recomp_jump(c, 0x7dd565u); return;  /* 007dd561 JMP 0x7dd565 */
}
void fn_007dd563(X86 *RECOMP_CTX c) {
    {   /* 007dd563 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + c->r[0] * 8u + 0x7f97ecu)));  /* 007dd565 MOVSX EAX,byte ptr [EDI + EAX*0x8 + 0x7f97ec] */
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 007dd56d SAR EAX,0x4 */
    {   /* 007dd570 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[0]));  /* 007dd573 MOV dword ptr [EBP + -0x30],EAX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7dd576u; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd576 JA 0x7ddbfa */
    c->eip = 0x7dd576u; recomp_jump(c, 0x7dd57cu); return;
}
void fn_007dd565(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + c->r[0] * 8u + 0x7f97ecu)));  /* 007dd565 MOVSX EAX,byte ptr [EDI + EAX*0x8 + 0x7f97ec] */
    c->r[0] = sar32_f(c, c->r[0], 0x4u);  /* 007dd56d SAR EAX,0x4 */
    {   /* 007dd570 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[0]));  /* 007dd573 MOV dword ptr [EBP + -0x30],EAX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7dd576u; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd576 JA 0x7ddbfa */
    c->eip = 0x7dd576u; recomp_jump(c, 0x7dd57cu); return;
}
void fn_007dd57c(X86 *RECOMP_CTX c) {
    {   /* 007dd57c JMP dword ptr [EAX*0x4 + 0x7ddc12] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x7ddc12u));
        switch (t_) {
        case 0x7dd583u: TAIL_FN(007dd583); return;
        case 0x7dd59eu: TAIL_FN(007dd59e); return;
        case 0x7dd5eau: TAIL_FN(007dd5ea); return;
        case 0x7dd621u: TAIL_FN(007dd621); return;
        case 0x7dd629u: TAIL_FN(007dd629); return;
        case 0x7dd65eu: TAIL_FN(007dd65e); return;
        case 0x7dd6afu: TAIL_FN(007dd6af); return;
        case 0x7dd6edu: TAIL_FN(007dd6ed); return;
        default: c->eip = 0x7dd57cu; recomp_jump(c, t_); return;
        }
    }
}
void fn_007dd583(X86 *RECOMP_CTX c) {
    {   /* 007dd583 OR dword ptr [EBP + -0x10],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(c->r[2]));  /* 007dd587 MOV dword ptr [EBP + -0x34],EDX */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[2]));  /* 007dd58a MOV dword ptr [EBP + -0x28],EDX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[2]));  /* 007dd58d MOV dword ptr [EBP + -0x20],EDX */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[2]));  /* 007dd590 MOV dword ptr [EBP + -0x1c],EDX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[2]));  /* 007dd593 MOV dword ptr [EBP + -0x4],EDX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 007dd596 MOV dword ptr [EBP + -0x24],EDX */
    c->eip = 0x7dd599u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd599 JMP 0x7ddbfa */
}
void fn_007dd59e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd59e MOVSX EAX,BL */
    {   /* 007dd5a1 SUB EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    if (c->eflags_zf) { c->eip = 0x7dd5a4u; recomp_jump(c, 0x7dd5e1u); return; }  /* 007dd5a4 JE 0x7dd5e1 */
    c->eip = 0x7dd5a4u; recomp_jump(c, 0x7dd5a6u); return;
}
void fn_007dd5a6(X86 *RECOMP_CTX c) {
    {   /* 007dd5a6 SUB EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x7dd5a9u; recomp_jump(c, 0x7dd5d8u); return; }  /* 007dd5a9 JE 0x7dd5d8 */
    c->eip = 0x7dd5a9u; recomp_jump(c, 0x7dd5abu); return;
}
void fn_007dd5ab(X86 *RECOMP_CTX c) {
    {   /* 007dd5ab SUB EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    if (c->eflags_zf) { c->eip = 0x7dd5aeu; recomp_jump(c, 0x7dd5cfu); return; }  /* 007dd5ae JE 0x7dd5cf */
    c->eip = 0x7dd5aeu; recomp_jump(c, 0x7dd5b0u); return;
}
void fn_007dd5b0(X86 *RECOMP_CTX c) {
    {   /* 007dd5b0 DEC EAX */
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
    {   /* 007dd5b1 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd5b2u; recomp_jump(c, 0x7dd5c6u); return; }  /* 007dd5b2 JE 0x7dd5c6 */
    c->eip = 0x7dd5b2u; recomp_jump(c, 0x7dd5b4u); return;
}
void fn_007dd5b4(X86 *RECOMP_CTX c) {
    {   /* 007dd5b4 SUB EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x7dd5b7u; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd5b7 JNE 0x7ddbfa */
    c->eip = 0x7dd5b7u; recomp_jump(c, 0x7dd5bdu); return;
}
void fn_007dd5bd(X86 *RECOMP_CTX c) {
    {   /* 007dd5bd OR dword ptr [EBP + -0x4],0x8 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x8u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd5c1u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd5c1 JMP 0x7ddbfa */
}
void fn_007dd5c6(X86 *RECOMP_CTX c) {
    {   /* 007dd5c6 OR dword ptr [EBP + -0x4],0x4 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x4u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd5cau; recomp_jump(c, 0x7ddbfau); return;  /* 007dd5ca JMP 0x7ddbfa */
}
void fn_007dd5cf(X86 *RECOMP_CTX c) {
    {   /* 007dd5cf OR dword ptr [EBP + -0x4],0x1 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd5d3u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd5d3 JMP 0x7ddbfa */
}
void fn_007dd5d8(X86 *RECOMP_CTX c) {
    {   /* 007dd5d8 OR byte ptr [EBP + -0x4],0x80 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd8(ad_) | 0x80u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd5dcu; recomp_jump(c, 0x7ddbfau); return;  /* 007dd5dc JMP 0x7ddbfa */
}
void fn_007dd5e1(X86 *RECOMP_CTX c) {
    {   /* 007dd5e1 OR dword ptr [EBP + -0x4],0x2 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd5e5u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd5e5 JMP 0x7ddbfa */
}
void fn_007dd5ea(X86 *RECOMP_CTX c) {
    {   /* 007dd5ea CMP BL,0x2a */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd5edu; recomp_jump(c, 0x7dd612u); return; }  /* 007dd5ed JNE 0x7dd612 */
    c->eip = 0x7dd5edu; recomp_jump(c, 0x7dd5efu); return;
}
void fn_007dd5ef(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd5ef LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd5f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd5f3 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd5f8u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd5f8u) return;
    }
    c->eip = 0x7dd5f3u; recomp_jump(c, 0x7dd5f8u); return;
}
void fn_007dd5f8(X86 *RECOMP_CTX c) {
    {   /* 007dd5f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd5fa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 007dd5fb MOV dword ptr [EBP + -0x20],EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd5feu; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd5fe JGE 0x7ddbfa */
    c->eip = 0x7dd5feu; recomp_jump(c, 0x7dd604u); return;
}
void fn_007dd604(X86 *RECOMP_CTX c) {
    {   /* 007dd604 OR dword ptr [EBP + -0x4],0x4 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x4u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd608 NEG EAX */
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
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 007dd60a MOV dword ptr [EBP + -0x20],EAX */
    c->eip = 0x7dd60du; recomp_jump(c, 0x7ddbfau); return;  /* 007dd60d JMP 0x7ddbfa */
}
void fn_007dd60a(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 007dd60a MOV dword ptr [EBP + -0x20],EAX */
    c->eip = 0x7dd60du; recomp_jump(c, 0x7ddbfau); return;  /* 007dd60d JMP 0x7ddbfa */
}
void fn_007dd612(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 007dd612 MOV EAX,dword ptr [EBP + -0x20] */
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd615 MOVSX ECX,BL */
    c->r[0] = (c->r[0] + c->r[0] * 4u);  /* 007dd618 LEA EAX,dword ptr [EAX + EAX*0x4] */
    c->r[0] = (c->r[1] + c->r[0] * 2u + 0xffffffd0u);  /* 007dd61b LEA EAX,dword ptr [ECX + EAX*0x2 + -0x30] */
    c->eip = 0x7dd61fu; recomp_jump(c, 0x7dd60au); return;  /* 007dd61f JMP 0x7dd60a */
}
void fn_007dd621(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[2]));  /* 007dd621 MOV dword ptr [EBP + -0x10],EDX */
    c->eip = 0x7dd624u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd624 JMP 0x7ddbfa */
}
void fn_007dd629(X86 *RECOMP_CTX c) {
    {   /* 007dd629 CMP BL,0x2a */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd62cu; recomp_jump(c, 0x7dd64cu); return; }  /* 007dd62c JNE 0x7dd64c */
    c->eip = 0x7dd62cu; recomp_jump(c, 0x7dd62eu); return;
}
void fn_007dd62e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd62e LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd631 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd632 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd637u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd637u) return;
    }
    c->eip = 0x7dd632u; recomp_jump(c, 0x7dd637u); return;
}
void fn_007dd637(X86 *RECOMP_CTX c) {
    {   /* 007dd637 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd639 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 007dd63a MOV dword ptr [EBP + -0x10],EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd63du; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd63d JGE 0x7ddbfa */
    c->eip = 0x7dd63du; recomp_jump(c, 0x7dd643u); return;
}
void fn_007dd643(X86 *RECOMP_CTX c) {
    {   /* 007dd643 OR dword ptr [EBP + -0x10],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffff0u);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd647u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd647 JMP 0x7ddbfa */
}
void fn_007dd64c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + c->r[1] * 4u);  /* 007dd64c LEA EAX,dword ptr [ECX + ECX*0x4] */
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd64f MOVSX ECX,BL */
    c->r[0] = (c->r[1] + c->r[0] * 2u + 0xffffffd0u);  /* 007dd652 LEA EAX,dword ptr [ECX + EAX*0x2 + -0x30] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 007dd656 MOV dword ptr [EBP + -0x10],EAX */
    c->eip = 0x7dd659u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd659 JMP 0x7ddbfa */
}
void fn_007dd65e(X86 *RECOMP_CTX c) {
    {   /* 007dd65e CMP BL,0x49 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x49u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd661u; recomp_jump(c, 0x7dd690u); return; }  /* 007dd661 JE 0x7dd690 */
    c->eip = 0x7dd661u; recomp_jump(c, 0x7dd663u); return;
}
void fn_007dd663(X86 *RECOMP_CTX c) {
    {   /* 007dd663 CMP BL,0x68 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x68u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd666u; recomp_jump(c, 0x7dd687u); return; }  /* 007dd666 JE 0x7dd687 */
    c->eip = 0x7dd666u; recomp_jump(c, 0x7dd668u); return;
}
void fn_007dd668(X86 *RECOMP_CTX c) {
    {   /* 007dd668 CMP BL,0x6c */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd66bu; recomp_jump(c, 0x7dd67eu); return; }  /* 007dd66b JE 0x7dd67e */
    c->eip = 0x7dd66bu; recomp_jump(c, 0x7dd66du); return;
}
void fn_007dd66d(X86 *RECOMP_CTX c) {
    {   /* 007dd66d CMP BL,0x77 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x77u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd670u; recomp_jump(c, 0x7ddbfau); return; }  /* 007dd670 JNE 0x7ddbfa */
    c->eip = 0x7dd670u; recomp_jump(c, 0x7dd676u); return;
}
void fn_007dd676(X86 *RECOMP_CTX c) {
    {   /* 007dd676 OR dword ptr [EBP + -0x4],ESI */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | c->r[6]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd679u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd679 JMP 0x7ddbfa */
}
void fn_007dd67e(X86 *RECOMP_CTX c) {
    {   /* 007dd67e OR dword ptr [EBP + -0x4],0x10 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x10u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd682u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd682 JMP 0x7ddbfa */
}
void fn_007dd687(X86 *RECOMP_CTX c) {
    {   /* 007dd687 OR dword ptr [EBP + -0x4],0x20 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7dd68bu; recomp_jump(c, 0x7ddbfau); return;  /* 007dd68b JMP 0x7ddbfa */
}
void fn_007dd690(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007dd690 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007dd693 CMP byte ptr [EAX],0x36 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd696u; recomp_jump(c, 0x7dd6acu); return; }  /* 007dd696 JNE 0x7dd6ac */
    c->eip = 0x7dd696u; recomp_jump(c, 0x7dd698u); return;
}
void fn_007dd698(X86 *RECOMP_CTX c) {
    {   /* 007dd698 CMP byte ptr [EAX + 0x1],0x34 */
        uint32_t ad_ = (c->r[0] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd69cu; recomp_jump(c, 0x7dd6acu); return; }  /* 007dd69c JNE 0x7dd6ac */
    c->eip = 0x7dd69cu; recomp_jump(c, 0x7dd69eu); return;
}
void fn_007dd69e(X86 *RECOMP_CTX c) {
    {   /* 007dd69e INC EAX */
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
    {   /* 007dd69f INC EAX */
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
    {   /* 007dd6a0 OR byte ptr [EBP + -0x3],0x80 */
        uint32_t ad_ = (c->r[5] + 0xfffffffdu);
        uint32_t r_ = (rd8(ad_) | 0x80u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 007dd6a4 MOV dword ptr [EBP + 0x8],EAX */
    c->eip = 0x7dd6a7u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd6a7 JMP 0x7ddbfa */
}
void fn_007dd6ac(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[2]));  /* 007dd6ac MOV dword ptr [EBP + -0x30],EDX */
    c->r[1] = rd32(0x87c590u);  /* 007dd6af MOV ECX,dword ptr [0x87c590] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 007dd6b5 MOV dword ptr [EBP + -0x24],EDX */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 007dd6b8 MOVZX EAX,BL */
    {   /* 007dd6bb TEST byte ptr [ECX + EAX*0x2 + 0x1],0x80 */
        uint32_t r_ = (rd8((c->r[1] + c->r[0] * 2u + 0x1u)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd6c0u; recomp_jump(c, 0x7dd6d9u); return; }  /* 007dd6c0 JE 0x7dd6d9 */
    c->eip = 0x7dd6c0u; recomp_jump(c, 0x7dd6c2u); return;
}
void fn_007dd6af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x87c590u);  /* 007dd6af MOV ECX,dword ptr [0x87c590] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 007dd6b5 MOV dword ptr [EBP + -0x24],EDX */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 007dd6b8 MOVZX EAX,BL */
    {   /* 007dd6bb TEST byte ptr [ECX + EAX*0x2 + 0x1],0x80 */
        uint32_t r_ = (rd8((c->r[1] + c->r[0] * 2u + 0x1u)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd6c0u; recomp_jump(c, 0x7dd6d9u); return; }  /* 007dd6c0 JE 0x7dd6d9 */
    c->eip = 0x7dd6c0u; recomp_jump(c, 0x7dd6c2u); return;
}
void fn_007dd6c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007dd6c2 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007dd6c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd6c6 MOVSX EAX,BL */
    {   /* 007dd6c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd6ca CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd6cfu);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7dd6cfu) return;
    }
    c->eip = 0x7dd6cau; recomp_jump(c, 0x7dd6cfu); return;
}
void fn_007dd6cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007dd6cf MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 007dd6d2 INC dword ptr [EBP + 0x8] */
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
    {   /* 007dd6d5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007dd6d6 MOV BL,byte ptr [EAX] */
    {   /* 007dd6d8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007dd6d9 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007dd6dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd6dd MOVSX EAX,BL */
    {   /* 007dd6e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd6e1 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd6e6u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7dd6e6u) return;
    }
    c->eip = 0x7dd6e1u; recomp_jump(c, 0x7dd6e6u); return;
}
void fn_007dd6d9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 007dd6d9 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 007dd6dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd6dd MOVSX EAX,BL */
    {   /* 007dd6e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd6e1 CALL 0x7ddc32 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd6e6u);
        recomp_call(c, 0x7ddc32u);
        if (c->eip != 0x7dd6e6u) return;
    }
    c->eip = 0x7dd6e1u; recomp_jump(c, 0x7dd6e6u); return;
}
void fn_007dd6e6(X86 *RECOMP_CTX c) {
    {   /* 007dd6e6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dd6e7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x7dd6e8u; recomp_jump(c, 0x7ddbfau); return;  /* 007dd6e8 JMP 0x7ddbfa */
}
void fn_007dd6ed(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd6ed MOVSX EAX,BL */
    {   /* 007dd6f0 CMP EAX,0x67 */
        uint32_t a_ = c->r[0], b_ = 0x67u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7dd6f3u; recomp_jump(c, 0x7dd913u); return; }  /* 007dd6f3 JG 0x7dd913 */
    c->eip = 0x7dd6f3u; recomp_jump(c, 0x7dd6f9u); return;
}
void fn_007dd6f9(X86 *RECOMP_CTX c) {
    {   /* 007dd6f9 CMP EAX,0x65 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd6fcu; recomp_jump(c, 0x7dd798u); return; }  /* 007dd6fc JGE 0x7dd798 */
    c->eip = 0x7dd6fcu; recomp_jump(c, 0x7dd702u); return;
}
void fn_007dd702(X86 *RECOMP_CTX c) {
    {   /* 007dd702 CMP EAX,0x58 */
        uint32_t a_ = c->r[0], b_ = 0x58u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x7dd705u; recomp_jump(c, 0x7dd7f5u); return; }  /* 007dd705 JG 0x7dd7f5 */
    c->eip = 0x7dd705u; recomp_jump(c, 0x7dd70bu); return;
}
void fn_007dd70b(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x7dd70bu; recomp_jump(c, 0x7dd987u); return; }  /* 007dd70b JE 0x7dd987 */
    c->eip = 0x7dd70bu; recomp_jump(c, 0x7dd711u); return;
}
void fn_007dd711(X86 *RECOMP_CTX c) {
    {   /* 007dd711 SUB EAX,0x43 */
        uint32_t a_ = c->r[0], b_ = 0x43u;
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
    if (c->eflags_zf) { c->eip = 0x7dd714u; recomp_jump(c, 0x7dd7b9u); return; }  /* 007dd714 JE 0x7dd7b9 */
    c->eip = 0x7dd714u; recomp_jump(c, 0x7dd71au); return;
}
void fn_007dd71a(X86 *RECOMP_CTX c) {
    {   /* 007dd71a DEC EAX */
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
    {   /* 007dd71b DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd71cu; recomp_jump(c, 0x7dd78eu); return; }  /* 007dd71c JE 0x7dd78e */
    c->eip = 0x7dd71cu; recomp_jump(c, 0x7dd71eu); return;
}
void fn_007dd71e(X86 *RECOMP_CTX c) {
    {   /* 007dd71e DEC EAX */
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
    {   /* 007dd71f DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd720u; recomp_jump(c, 0x7dd78eu); return; }  /* 007dd720 JE 0x7dd78e */
    c->eip = 0x7dd720u; recomp_jump(c, 0x7dd722u); return;
}
void fn_007dd722(X86 *RECOMP_CTX c) {
    {   /* 007dd722 SUB EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    if (!c->eflags_zf) { c->eip = 0x7dd725u; recomp_jump(c, 0x7ddb12u); return; }  /* 007dd725 JNE 0x7ddb12 */
    c->eip = 0x7dd725u; recomp_jump(c, 0x7dd72bu); return;
}
void fn_007dd72b(X86 *RECOMP_CTX c) {
    {   /* 007dd72b TEST word ptr [EBP + -0x4],0x830 */
        uint32_t r_ = (rd16((c->r[5] + 0xfffffffcu)) & 0x830u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd731u; recomp_jump(c, 0x7dd737u); return; }  /* 007dd731 JNE 0x7dd737 */
    c->eip = 0x7dd731u; recomp_jump(c, 0x7dd733u); return;
}
void fn_007dd733(X86 *RECOMP_CTX c) {
    {   /* 007dd733 OR byte ptr [EBP + -0x3],0x8 */
        uint32_t ad_ = (c->r[5] + 0xfffffffdu);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[5] + 0xfffffff0u));  /* 007dd737 MOV ESI,dword ptr [EBP + -0x10] */
    {   /* 007dd73a CMP ESI,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x7dd73du; recomp_jump(c, 0x7dd744u); return; }  /* 007dd73d JNE 0x7dd744 */
    c->eip = 0x7dd73du; recomp_jump(c, 0x7dd73fu); return;
}
void fn_007dd737(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xfffffff0u));  /* 007dd737 MOV ESI,dword ptr [EBP + -0x10] */
    {   /* 007dd73a CMP ESI,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x7dd73du; recomp_jump(c, 0x7dd744u); return; }  /* 007dd73d JNE 0x7dd744 */
    c->eip = 0x7dd73du; recomp_jump(c, 0x7dd73fu); return;
}
void fn_007dd73f(X86 *RECOMP_CTX c) {
    c->r[6] = 0x7fffffffu;  /* 007dd73f MOV ESI,0x7fffffff */
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd744 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd747 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd748 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd74du);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd74du) return;
    }
    c->eip = 0x7dd748u; recomp_jump(c, 0x7dd74du); return;
}
void fn_007dd744(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd744 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd747 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd748 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd74du);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd74du) return;
    }
    c->eip = 0x7dd748u; recomp_jump(c, 0x7dd74du); return;
}
void fn_007dd74d(X86 *RECOMP_CTX c) {
    {   /* 007dd74d TEST word ptr [EBP + -0x4],0x810 */
        uint32_t r_ = (rd16((c->r[5] + 0xfffffffcu)) & 0x810u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd753 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = c->r[0];  /* 007dd754 MOV ECX,EAX */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 007dd756 MOV dword ptr [EBP + -0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x7dd759u; recomp_jump(c, 0x7dd95bu); return; }  /* 007dd759 JE 0x7dd95b */
    c->eip = 0x7dd759u; recomp_jump(c, 0x7dd75fu); return;
}
void fn_007dd75f(X86 *RECOMP_CTX c) {
    {   /* 007dd75f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd761u; recomp_jump(c, 0x7dd76cu); return; }  /* 007dd761 JNE 0x7dd76c */
    c->eip = 0x7dd761u; recomp_jump(c, 0x7dd763u); return;
}
void fn_007dd763(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x87c4ccu);  /* 007dd763 MOV ECX,dword ptr [0x87c4cc] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 007dd769 MOV dword ptr [EBP + -0x8],ECX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x1u));  /* 007dd76c MOV dword ptr [EBP + -0x24],0x1 */
    c->r[0] = c->r[1];  /* 007dd773 MOV EAX,ECX */
    c->r[2] = c->r[6];  /* 007dd775 MOV EDX,ESI */
    {   /* 007dd777 DEC ESI */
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
    {   /* 007dd778 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd77au; recomp_jump(c, 0x7dd952u); return; }  /* 007dd77a JE 0x7dd952 */
    c->eip = 0x7dd77au; recomp_jump(c, 0x7dd780u); return;
}
void fn_007dd76c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x1u));  /* 007dd76c MOV dword ptr [EBP + -0x24],0x1 */
    c->r[0] = c->r[1];  /* 007dd773 MOV EAX,ECX */
    c->r[2] = c->r[6];  /* 007dd775 MOV EDX,ESI */
    {   /* 007dd777 DEC ESI */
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
    {   /* 007dd778 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd77au; recomp_jump(c, 0x7dd952u); return; }  /* 007dd77a JE 0x7dd952 */
    c->eip = 0x7dd77au; recomp_jump(c, 0x7dd780u); return;
}
void fn_007dd775(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6];  /* 007dd775 MOV EDX,ESI */
    {   /* 007dd777 DEC ESI */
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
    {   /* 007dd778 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd77au; recomp_jump(c, 0x7dd952u); return; }  /* 007dd77a JE 0x7dd952 */
    c->eip = 0x7dd77au; recomp_jump(c, 0x7dd780u); return;
}
void fn_007dd780(X86 *RECOMP_CTX c) {
    {   /* 007dd780 CMP word ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x7dd784u; recomp_jump(c, 0x7dd952u); return; }  /* 007dd784 JE 0x7dd952 */
    c->eip = 0x7dd784u; recomp_jump(c, 0x7dd78au); return;
}
void fn_007dd78a(X86 *RECOMP_CTX c) {
    {   /* 007dd78a INC EAX */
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
    {   /* 007dd78b INC EAX */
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
    c->eip = 0x7dd78cu; recomp_jump(c, 0x7dd775u); return;  /* 007dd78c JMP 0x7dd775 */
}
void fn_007dd78e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(0x1u));  /* 007dd78e MOV dword ptr [EBP + -0x34],0x1 */
    {   /* 007dd795 ADD BL,0x20 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd798 OR dword ptr [EBP + -0x4],0x40 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x40u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[5] + 0xfffffdb8u);  /* 007dd79c LEA EDI,dword ptr [EBP + -0x248] */
    {   /* 007dd7a2 CMP ECX,EDX */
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
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[7]));  /* 007dd7a4 MOV dword ptr [EBP + -0x8],EDI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd7a7u; recomp_jump(c, 0x7dd87au); return; }  /* 007dd7a7 JGE 0x7dd87a */
    c->eip = 0x7dd7a7u; recomp_jump(c, 0x7dd7adu); return;
}
void fn_007dd798(X86 *RECOMP_CTX c) {
    {   /* 007dd798 OR dword ptr [EBP + -0x4],0x40 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0x40u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[5] + 0xfffffdb8u);  /* 007dd79c LEA EDI,dword ptr [EBP + -0x248] */
    {   /* 007dd7a2 CMP ECX,EDX */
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
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[7]));  /* 007dd7a4 MOV dword ptr [EBP + -0x8],EDI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd7a7u; recomp_jump(c, 0x7dd87au); return; }  /* 007dd7a7 JGE 0x7dd87a */
    c->eip = 0x7dd7a7u; recomp_jump(c, 0x7dd7adu); return;
}
void fn_007dd7ad(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x6u));  /* 007dd7ad MOV dword ptr [EBP + -0x10],0x6 */
    c->eip = 0x7dd7b4u; recomp_jump(c, 0x7dd888u); return;  /* 007dd7b4 JMP 0x7dd888 */
}
void fn_007dd7b9(X86 *RECOMP_CTX c) {
    {   /* 007dd7b9 TEST word ptr [EBP + -0x4],0x830 */
        uint32_t r_ = (rd16((c->r[5] + 0xfffffffcu)) & 0x830u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd7bfu; recomp_jump(c, 0x7dd7c4u); return; }  /* 007dd7bf JNE 0x7dd7c4 */
    c->eip = 0x7dd7bfu; recomp_jump(c, 0x7dd7c1u); return;
}
void fn_007dd7c1(X86 *RECOMP_CTX c) {
    {   /* 007dd7c1 OR dword ptr [EBP + -0x4],ESI */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | c->r[6]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd7c4 TEST word ptr [EBP + -0x4],0x810 */
        uint32_t r_ = (rd16((c->r[5] + 0xfffffffcu)) & 0x810u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd7ca LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd7cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd7ceu; recomp_jump(c, 0x7dd80bu); return; }  /* 007dd7ce JE 0x7dd80b */
    c->eip = 0x7dd7ceu; recomp_jump(c, 0x7dd7d0u); return;
}
void fn_007dd7c4(X86 *RECOMP_CTX c) {
    {   /* 007dd7c4 TEST word ptr [EBP + -0x4],0x810 */
        uint32_t r_ = (rd16((c->r[5] + 0xfffffffcu)) & 0x810u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd7ca LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd7cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd7ceu; recomp_jump(c, 0x7dd80bu); return; }  /* 007dd7ce JE 0x7dd80b */
    c->eip = 0x7dd7ceu; recomp_jump(c, 0x7dd7d0u); return;
}
void fn_007dd7d0(X86 *RECOMP_CTX c) {
    {   /* 007dd7d0 CALL 0x7ddcc8 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd7d5u);
        recomp_call(c, 0x7ddcc8u);
        if (c->eip != 0x7dd7d5u) return;
    }
    c->eip = 0x7dd7d0u; recomp_jump(c, 0x7dd7d5u); return;
}
void fn_007dd7d5(X86 *RECOMP_CTX c) {
    {   /* 007dd7d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd7d6 LEA EAX,dword ptr [EBP + -0x248] */
    {   /* 007dd7dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd7dd CALL 0x7d777d */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd7e2u);
        recomp_call(c, 0x7d777du);
        if (c->eip != 0x7dd7e2u) return;
    }
    c->eip = 0x7dd7ddu; recomp_jump(c, 0x7dd7e2u); return;
}
void fn_007dd7e2(X86 *RECOMP_CTX c) {
    {   /* 007dd7e2 ADD ESP,0xc */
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
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 007dd7e5 MOV dword ptr [EBP + -0xc],EAX */
    {   /* 007dd7e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7dd7eau; recomp_jump(c, 0x7dd81eu); return; }  /* 007dd7ea JGE 0x7dd81e */
    c->eip = 0x7dd7eau; recomp_jump(c, 0x7dd7ecu); return;
}
void fn_007dd7ec(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(0x1u));  /* 007dd7ec MOV dword ptr [EBP + -0x28],0x1 */
    c->eip = 0x7dd7f3u; recomp_jump(c, 0x7dd81eu); return;  /* 007dd7f3 JMP 0x7dd81e */
}
void fn_007dd7f5(X86 *RECOMP_CTX c) {
    {   /* 007dd7f5 SUB EAX,0x5a */
        uint32_t a_ = c->r[0], b_ = 0x5au;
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
    if (c->eflags_zf) { c->eip = 0x7dd7f8u; recomp_jump(c, 0x7dd82cu); return; }  /* 007dd7f8 JE 0x7dd82c */
    c->eip = 0x7dd7f8u; recomp_jump(c, 0x7dd7fau); return;
}
void fn_007dd7fa(X86 *RECOMP_CTX c) {
    {   /* 007dd7fa SUB EAX,0x9 */
        uint32_t a_ = c->r[0], b_ = 0x9u;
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
    if (c->eflags_zf) { c->eip = 0x7dd7fdu; recomp_jump(c, 0x7dd7c4u); return; }  /* 007dd7fd JE 0x7dd7c4 */
    c->eip = 0x7dd7fdu; recomp_jump(c, 0x7dd7ffu); return;
}
void fn_007dd7ff(X86 *RECOMP_CTX c) {
    {   /* 007dd7ff DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd800u; recomp_jump(c, 0x7dd9edu); return; }  /* 007dd800 JE 0x7dd9ed */
    c->eip = 0x7dd800u; recomp_jump(c, 0x7dd806u); return;
}
void fn_007dd806(X86 *RECOMP_CTX c) {
    c->eip = 0x7dd806u; recomp_jump(c, 0x7ddb12u); return;  /* 007dd806 JMP 0x7ddb12 */
}
void fn_007dd80b(X86 *RECOMP_CTX c) {
    {   /* 007dd80b CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd810u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd810u) return;
    }
    c->eip = 0x7dd80bu; recomp_jump(c, 0x7dd810u); return;
}
void fn_007dd810(X86 *RECOMP_CTX c) {
    {   /* 007dd810 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr8((c->r[5] + 0xfffffdb8u), (uint8_t)((uint8_t)c->r[0]));  /* 007dd811 MOV byte ptr [EBP + -0x248],AL */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(0x1u));  /* 007dd817 MOV dword ptr [EBP + -0xc],0x1 */
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd81e LEA EAX,dword ptr [EBP + -0x248] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 007dd824 MOV dword ptr [EBP + -0x8],EAX */
    c->eip = 0x7dd827u; recomp_jump(c, 0x7ddb12u); return;  /* 007dd827 JMP 0x7ddb12 */
}
void fn_007dd81e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd81e LEA EAX,dword ptr [EBP + -0x248] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 007dd824 MOV dword ptr [EBP + -0x8],EAX */
    c->eip = 0x7dd827u; recomp_jump(c, 0x7ddb12u); return;  /* 007dd827 JMP 0x7ddb12 */
}
void fn_007dd82c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 007dd82c LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd82f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd830 CALL 0x7ddcab */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd835u);
        recomp_call(c, 0x7ddcabu);
        if (c->eip != 0x7dd835u) return;
    }
    c->eip = 0x7dd830u; recomp_jump(c, 0x7dd835u); return;
}
void fn_007dd835(X86 *RECOMP_CTX c) {
    {   /* 007dd835 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007dd837 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x7dd838u; recomp_jump(c, 0x7dd86cu); return; }  /* 007dd838 JE 0x7dd86c */
    c->eip = 0x7dd838u; recomp_jump(c, 0x7dd83au); return;
}
void fn_007dd83a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 007dd83a MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 007dd83d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd83fu; recomp_jump(c, 0x7dd86cu); return; }  /* 007dd83f JE 0x7dd86c */
    c->eip = 0x7dd83fu; recomp_jump(c, 0x7dd841u); return;
}
void fn_007dd841(X86 *RECOMP_CTX c) {
    {   /* 007dd841 TEST dword ptr [EBP + -0x4],ESI */
        uint32_t r_ = (rd32((c->r[5] + 0xfffffffcu)) & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd844u; recomp_jump(c, 0x7dd85du); return; }  /* 007dd844 JE 0x7dd85d */
    c->eip = 0x7dd844u; recomp_jump(c, 0x7dd846u); return;
}
void fn_007dd846(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 007dd846 MOVSX EAX,word ptr [EAX] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 007dd849 SHR EAX,0x1 */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 007dd84b MOV dword ptr [EBP + -0x8],ECX */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 007dd84e MOV dword ptr [EBP + -0xc],EAX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(0x1u));  /* 007dd851 MOV dword ptr [EBP + -0x24],0x1 */
    c->eip = 0x7dd858u; recomp_jump(c, 0x7ddb12u); return;  /* 007dd858 JMP 0x7ddb12 */
}
void fn_007dd85d(X86 *RECOMP_CTX c) {
    {   /* 007dd85d AND dword ptr [EBP + -0x24],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 007dd861 MOV dword ptr [EBP + -0x8],ECX */
    c->r[0] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 007dd864 MOVSX EAX,word ptr [EAX] */
    c->eip = 0x7dd867u; recomp_jump(c, 0x7ddb0fu); return;  /* 007dd867 JMP 0x7ddb0f */
}
void fn_007dd86c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x87c4c8u);  /* 007dd86c MOV EAX,dword ptr [0x87c4c8] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 007dd871 MOV dword ptr [EBP + -0x8],EAX */
    {   /* 007dd874 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7dd875u; recomp_jump(c, 0x7dd908u); return;  /* 007dd875 JMP 0x7dd908 */
}
void fn_007dd87a(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x7dd87au; recomp_jump(c, 0x7dd888u); return; }  /* 007dd87a JNE 0x7dd888 */
    c->eip = 0x7dd87au; recomp_jump(c, 0x7dd87cu); return;
}
void fn_007dd87c(X86 *RECOMP_CTX c) {
    {   /* 007dd87c CMP BL,0x67 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x67u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd87fu; recomp_jump(c, 0x7dd888u); return; }  /* 007dd87f JNE 0x7dd888 */
    c->eip = 0x7dd87fu; recomp_jump(c, 0x7dd881u); return;
}
void fn_007dd881(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x1u));  /* 007dd881 MOV dword ptr [EBP + -0x10],0x1 */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007dd888 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd88b PUSH dword ptr [EBP + -0x34] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffccu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd88e ADD EAX,0x8 */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 007dd891 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 007dd894 PUSH dword ptr [EBP + -0x10] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff0u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[0] + 0xfffffff8u));  /* 007dd897 MOV ECX,dword ptr [EAX + -0x8] */
    wr32((c->r[5] + 0xffffffb8u), (uint32_t)(c->r[1]));  /* 007dd89a MOV dword ptr [EBP + -0x48],ECX */
    c->r[0] = rd32((c->r[0] + 0xfffffffcu));  /* 007dd89d MOV EAX,dword ptr [EAX + -0x4] */
    wr32((c->r[5] + 0xffffffbcu), (uint32_t)(c->r[0]));  /* 007dd8a0 MOV dword ptr [EBP + -0x44],EAX */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd8a3 MOVSX EAX,BL */
    {   /* 007dd8a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd8a7 LEA EAX,dword ptr [EBP + -0x248] */
    {   /* 007dd8ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffb8u);  /* 007dd8ae LEA EAX,dword ptr [EBP + -0x48] */
    {   /* 007dd8b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd8b2 CALL dword ptr [0x87c4d0] */
        uint32_t t_ = rd32(0x87c4d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x7dd8b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd8b8u) return;
    }
    c->eip = 0x7dd8b2u; recomp_jump(c, 0x7dd8b8u); return;
}
void fn_007dd888(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007dd888 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007dd88b PUSH dword ptr [EBP + -0x34] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffccu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd88e ADD EAX,0x8 */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 007dd891 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 007dd894 PUSH dword ptr [EBP + -0x10] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff0u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[0] + 0xfffffff8u));  /* 007dd897 MOV ECX,dword ptr [EAX + -0x8] */
    wr32((c->r[5] + 0xffffffb8u), (uint32_t)(c->r[1]));  /* 007dd89a MOV dword ptr [EBP + -0x48],ECX */
    c->r[0] = rd32((c->r[0] + 0xfffffffcu));  /* 007dd89d MOV EAX,dword ptr [EAX + -0x4] */
    wr32((c->r[5] + 0xffffffbcu), (uint32_t)(c->r[0]));  /* 007dd8a0 MOV dword ptr [EBP + -0x44],EAX */
    c->r[0] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 007dd8a3 MOVSX EAX,BL */
    {   /* 007dd8a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd8a7 LEA EAX,dword ptr [EBP + -0x248] */
    {   /* 007dd8ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffb8u);  /* 007dd8ae LEA EAX,dword ptr [EBP + -0x48] */
    {   /* 007dd8b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd8b2 CALL dword ptr [0x87c4d0] */
        uint32_t t_ = rd32(0x87c4d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x7dd8b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd8b8u) return;
    }
    c->eip = 0x7dd8b2u; recomp_jump(c, 0x7dd8b8u); return;
}
void fn_007dd8b8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xfffffffcu));  /* 007dd8b8 MOV ESI,dword ptr [EBP + -0x4] */
    {   /* 007dd8bb ADD ESP,0x14 */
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
    {   /* 007dd8be AND ESI,0x80 */
        uint32_t r_ = (c->r[6] & 0x80u) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd8c4u; recomp_jump(c, 0x7dd8dau); return; }  /* 007dd8c4 JE 0x7dd8da */
    c->eip = 0x7dd8c4u; recomp_jump(c, 0x7dd8c6u); return;
}
void fn_007dd8c6(X86 *RECOMP_CTX c) {
    {   /* 007dd8c6 CMP dword ptr [EBP + -0x10],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7dd8cau; recomp_jump(c, 0x7dd8dau); return; }  /* 007dd8ca JNE 0x7dd8da */
    c->eip = 0x7dd8cau; recomp_jump(c, 0x7dd8ccu); return;
}
void fn_007dd8cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd8cc LEA EAX,dword ptr [EBP + -0x248] */
    {   /* 007dd8d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd8d3 CALL dword ptr [0x87c4dc] */
        uint32_t t_ = rd32(0x87c4dcu);
        c->r[4] -= 4; wr32(c->r[4], 0x7dd8d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd8d9u) return;
    }
    c->eip = 0x7dd8d3u; recomp_jump(c, 0x7dd8d9u); return;
}
void fn_007dd8d9(X86 *RECOMP_CTX c) {
    {   /* 007dd8d9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dd8da CMP BL,0x67 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x67u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd8ddu; recomp_jump(c, 0x7dd8f1u); return; }  /* 007dd8dd JNE 0x7dd8f1 */
    c->eip = 0x7dd8ddu; recomp_jump(c, 0x7dd8dfu); return;
}
void fn_007dd8da(X86 *RECOMP_CTX c) {
    {   /* 007dd8da CMP BL,0x67 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x67u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd8ddu; recomp_jump(c, 0x7dd8f1u); return; }  /* 007dd8dd JNE 0x7dd8f1 */
    c->eip = 0x7dd8ddu; recomp_jump(c, 0x7dd8dfu); return;
}
void fn_007dd8df(X86 *RECOMP_CTX c) {
    {   /* 007dd8df TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd8e1u; recomp_jump(c, 0x7dd8f1u); return; }  /* 007dd8e1 JNE 0x7dd8f1 */
    c->eip = 0x7dd8e1u; recomp_jump(c, 0x7dd8e3u); return;
}
void fn_007dd8e3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xfffffdb8u);  /* 007dd8e3 LEA EAX,dword ptr [EBP + -0x248] */
    {   /* 007dd8e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd8ea CALL dword ptr [0x87c4d4] */
        uint32_t t_ = rd32(0x87c4d4u);
        c->r[4] -= 4; wr32(c->r[4], 0x7dd8f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x7dd8f0u) return;
    }
    c->eip = 0x7dd8eau; recomp_jump(c, 0x7dd8f0u); return;
}
void fn_007dd8f0(X86 *RECOMP_CTX c) {
    {   /* 007dd8f0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 007dd8f1 CMP byte ptr [EBP + -0x248],0x2d */
        uint32_t ad_ = (c->r[5] + 0xfffffdb8u);
        uint32_t a_ = rd8(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd8f8u; recomp_jump(c, 0x7dd907u); return; }  /* 007dd8f8 JNE 0x7dd907 */
    c->eip = 0x7dd8f8u; recomp_jump(c, 0x7dd8fau); return;
}
void fn_007dd8f1(X86 *RECOMP_CTX c) {
    {   /* 007dd8f1 CMP byte ptr [EBP + -0x248],0x2d */
        uint32_t ad_ = (c->r[5] + 0xfffffdb8u);
        uint32_t a_ = rd8(ad_), b_ = 0x2du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd8f8u; recomp_jump(c, 0x7dd907u); return; }  /* 007dd8f8 JNE 0x7dd907 */
    c->eip = 0x7dd8f8u; recomp_jump(c, 0x7dd8fau); return;
}
void fn_007dd8fa(X86 *RECOMP_CTX c) {
    {   /* 007dd8fa OR byte ptr [EBP + -0x3],0x1 */
        uint32_t ad_ = (c->r[5] + 0xfffffffdu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[5] + 0xfffffdb9u);  /* 007dd8fe LEA EDI,dword ptr [EBP + -0x247] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[7]));  /* 007dd904 MOV dword ptr [EBP + -0x8],EDI */
    {   /* 007dd907 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd908 CALL 0x7d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd90du);
        recomp_call(c, 0x7d15a0u);
        if (c->eip != 0x7dd90du) return;
    }
    c->eip = 0x7dd908u; recomp_jump(c, 0x7dd90du); return;
}
void fn_007dd907(X86 *RECOMP_CTX c) {
    {   /* 007dd907 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007dd908 CALL 0x7d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd90du);
        recomp_call(c, 0x7d15a0u);
        if (c->eip != 0x7dd90du) return;
    }
    c->eip = 0x7dd908u; recomp_jump(c, 0x7dd90du); return;
}
void fn_007dd908(X86 *RECOMP_CTX c) {
    {   /* 007dd908 CALL 0x7d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7dd90du);
        recomp_call(c, 0x7d15a0u);
        if (c->eip != 0x7dd90du) return;
    }
    c->eip = 0x7dd908u; recomp_jump(c, 0x7dd90du); return;
}
void fn_007dd90d(X86 *RECOMP_CTX c) {
    {   /* 007dd90d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x7dd90eu; recomp_jump(c, 0x7ddb0fu); return;  /* 007dd90e JMP 0x7ddb0f */
}
void fn_007dd913(X86 *RECOMP_CTX c) {
    {   /* 007dd913 SUB EAX,0x69 */
        uint32_t a_ = c->r[0], b_ = 0x69u;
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
    if (c->eflags_zf) { c->eip = 0x7dd916u; recomp_jump(c, 0x7dd9edu); return; }  /* 007dd916 JE 0x7dd9ed */
    c->eip = 0x7dd916u; recomp_jump(c, 0x7dd91cu); return;
}
void fn_007dd91c(X86 *RECOMP_CTX c) {
    {   /* 007dd91c SUB EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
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
    if (c->eflags_zf) { c->eip = 0x7dd91fu; recomp_jump(c, 0x7dd9c3u); return; }  /* 007dd91f JE 0x7dd9c3 */
    c->eip = 0x7dd91fu; recomp_jump(c, 0x7dd925u); return;
}
void fn_007dd925(X86 *RECOMP_CTX c) {
    {   /* 007dd925 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd926u; recomp_jump(c, 0x7dd9b0u); return; }  /* 007dd926 JE 0x7dd9b0 */
    c->eip = 0x7dd926u; recomp_jump(c, 0x7dd92cu); return;
}
void fn_007dd92c(X86 *RECOMP_CTX c) {
    {   /* 007dd92c DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd92du; recomp_jump(c, 0x7dd980u); return; }  /* 007dd92d JE 0x7dd980 */
    c->eip = 0x7dd92du; recomp_jump(c, 0x7dd92fu); return;
}
void fn_007dd92f(X86 *RECOMP_CTX c) {
    {   /* 007dd92f SUB EAX,0x3 */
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
    if (c->eflags_zf) { c->eip = 0x7dd932u; recomp_jump(c, 0x7dd737u); return; }  /* 007dd932 JE 0x7dd737 */
    c->eip = 0x7dd932u; recomp_jump(c, 0x7dd938u); return;
}
void fn_007dd938(X86 *RECOMP_CTX c) {
    {   /* 007dd938 DEC EAX */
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
    {   /* 007dd939 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7dd93au; recomp_jump(c, 0x7dd9f1u); return; }  /* 007dd93a JE 0x7dd9f1 */
    c->eip = 0x7dd93au; recomp_jump(c, 0x7dd940u); return;
}
void fn_007dd940(X86 *RECOMP_CTX c) {
    {   /* 007dd940 SUB EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x7dd943u; recomp_jump(c, 0x7ddb12u); return; }  /* 007dd943 JNE 0x7ddb12 */
    c->eip = 0x7dd943u; recomp_jump(c, 0x7dd949u); return;
}
void fn_007dd949(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(0x27u));  /* 007dd949 MOV dword ptr [EBP + -0x2c],0x27 */
    c->eip = 0x7dd950u; recomp_jump(c, 0x7dd98eu); return;  /* 007dd950 JMP 0x7dd98e */
}
void fn_007dd952(X86 *RECOMP_CTX c) {
    {   /* 007dd952 SUB EAX,ECX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 007dd954 SAR EAX,0x1 */
    c->eip = 0x7dd956u; recomp_jump(c, 0x7ddb0fu); return;  /* 007dd956 JMP 0x7ddb0f */
}
void fn_007dd95b(X86 *RECOMP_CTX c) {
    {   /* 007dd95b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7dd95du; recomp_jump(c, 0x7dd968u); return; }  /* 007dd95d JNE 0x7dd968 */
    c->eip = 0x7dd95du; recomp_jump(c, 0x7dd95fu); return;
}
void fn_007dd95f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0x87c4c8u);  /* 007dd95f MOV ECX,dword ptr [0x87c4c8] */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 007dd965 MOV dword ptr [EBP + -0x8],ECX */
    c->r[0] = c->r[1];  /* 007dd968 MOV EAX,ECX */
    c->r[2] = c->r[6];  /* 007dd96a MOV EDX,ESI */
    {   /* 007dd96c DEC ESI */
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
    {   /* 007dd96d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd979u); return; }  /* 007dd96f JE 0x7dd979 */
    c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd971u); return;
}
void fn_007dd968(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007dd968 MOV EAX,ECX */
    c->r[2] = c->r[6];  /* 007dd96a MOV EDX,ESI */
    {   /* 007dd96c DEC ESI */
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
    {   /* 007dd96d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd979u); return; }  /* 007dd96f JE 0x7dd979 */
    c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd971u); return;
}
void fn_007dd96a(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6];  /* 007dd96a MOV EDX,ESI */
    {   /* 007dd96c DEC ESI */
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
    {   /* 007dd96d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd979u); return; }  /* 007dd96f JE 0x7dd979 */
    c->eip = 0x7dd96fu; recomp_jump(c, 0x7dd971u); return;
}
void fn_007dd971(X86 *RECOMP_CTX c) {
    {   /* 007dd971 CMP byte ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7dd974u; recomp_jump(c, 0x7dd979u); return; }  /* 007dd974 JE 0x7dd979 */
    c->eip = 0x7dd974u; recomp_jump(c, 0x7dd976u); return;
}
void fn_007dd976(X86 *RECOMP_CTX c) {
    {   /* 007dd976 INC EAX */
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
    c->eip = 0x7dd977u; recomp_jump(c, 0x7dd96au); return;  /* 007dd977 JMP 0x7dd96a */
}
void fn_007dd979(X86 *RECOMP_CTX c) {
    {   /* 007dd979 SUB EAX,ECX */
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
    c->eip = 0x7dd97bu; recomp_jump(c, 0x7ddb0fu); return;  /* 007dd97b JMP 0x7ddb0f */
}
void fn_007dd980(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(0x8u));  /* 007dd980 MOV dword ptr [EBP + -0x10],0x8 */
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