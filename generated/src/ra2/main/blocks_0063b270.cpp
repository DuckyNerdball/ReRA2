#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_0063b270(X86 *RECOMP_CTX c) {
    {   /* 0063b270 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0063b271 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0063b275 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0063b276 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0063b27a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0063b27b MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0063b27f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0063b280 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0063b284 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b285 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[7];  /* 0063b286 MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 0063b288 MOV ECX,ESI */
    {   /* 0063b28a CALL 0x5ffb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x63b28fu);
        recomp_call(c, 0x5ffb00u);
        if (c->eip != 0x63b28fu) return;
    }
    c->eip = 0x63b28au; recomp_jump(c, 0x63b28fu); return;
}
void fn_0063b28f(X86 *RECOMP_CTX c) {
    {   /* 0063b28f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b291u; recomp_jump(c, 0x63b2f1u); return; }  /* 0063b291 JNE 0x63b2f1 */
    c->eip = 0x63b291u; recomp_jump(c, 0x63b293u); return;
}
void fn_0063b293(X86 *RECOMP_CTX c) {
    {   /* 0063b293 CMP EDI,0x111 */
        uint32_t a_ = c->r[7], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x63b299u; recomp_jump(c, 0x63b2cdu); return; }  /* 0063b299 JE 0x63b2cd */
    c->eip = 0x63b299u; recomp_jump(c, 0x63b29bu); return;
}
void fn_0063b29b(X86 *RECOMP_CTX c) {
    {   /* 0063b29b CMP EDI,0x497 */
        uint32_t a_ = c->r[7], b_ = 0x497u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b2a1u; recomp_jump(c, 0x63b2efu); return; }  /* 0063b2a1 JNE 0x63b2ef */
    c->eip = 0x63b2a1u; recomp_jump(c, 0x63b2a3u); return;
}
void fn_0063b2a3(X86 *RECOMP_CTX c) {
    {   /* 0063b2a3 PUSH 0x6e7 */
        uint32_t v_ = 0x6e7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2a9 CALL dword ptr [0x79a49c] */
        uint32_t t_ = rd32(0x79a49cu);
        c->r[4] -= 4; wr32(c->r[4], 0x63b2afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x63b2afu) return;
    }
    c->eip = 0x63b2a9u; recomp_jump(c, 0x63b2afu); return;
}
void fn_0063b2af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xab66e8u);  /* 0063b2af MOV ECX,dword ptr [0xab66e8] */
    {   /* 0063b2b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2b8 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2be CALL dword ptr [0x79a4a0] */
        uint32_t t_ = rd32(0x79a4a0u);
        c->r[4] -= 4; wr32(c->r[4], 0x63b2c4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x63b2c4u) return;
    }
    c->eip = 0x63b2beu; recomp_jump(c, 0x63b2c4u); return;
}
void fn_0063b2c4(X86 *RECOMP_CTX c) {
    {   /* 0063b2c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063b2c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b2c6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0063b2c7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063b2c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0063b2ca RET 0x10 */
}
void fn_0063b2cd(X86 *RECOMP_CTX c) {
    {   /* 0063b2cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2ce CALL dword ptr [0x79a3f4] */
        uint32_t t_ = rd32(0x79a3f4u);
        c->r[4] -= 4; wr32(c->r[4], 0x63b2d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x63b2d4u) return;
    }
    c->eip = 0x63b2ceu; recomp_jump(c, 0x63b2d4u); return;
}
void fn_0063b2d4(X86 *RECOMP_CTX c) {
    {   /* 0063b2d4 CMP EAX,0x423 */
        uint32_t a_ = c->r[0], b_ = 0x423u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x63b2d9u; recomp_jump(c, 0x63b2efu); return; }  /* 0063b2d9 JNE 0x63b2ef */
    c->eip = 0x63b2d9u; recomp_jump(c, 0x63b2dbu); return;
}
void fn_0063b2db(X86 *RECOMP_CTX c) {
    c->r[5] = shr32_f(c, c->r[5], 0x10u);  /* 0063b2db SHR EBP,0x10 */
    if (!c->eflags_zf) { c->eip = 0x63b2deu; recomp_jump(c, 0x63b2efu); return; }  /* 0063b2de JNE 0x63b2ef */
    c->eip = 0x63b2deu; recomp_jump(c, 0x63b2e0u); return;
}
void fn_0063b2e0(X86 *RECOMP_CTX c) {
    {   /* 0063b2e0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0063b2e3 CALL dword ptr [0x79a48c] */
        uint32_t t_ = rd32(0x79a48cu);
        c->r[4] -= 4; wr32(c->r[4], 0x63b2e9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x63b2e9u) return;
    }
    c->eip = 0x63b2e3u; recomp_jump(c, 0x63b2e9u); return;
}
void fn_0063b2e9(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x423u));  /* 0063b2e9 MOV dword ptr [EAX],0x423 */
    {   /* 0063b2ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063b2f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063b2f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b2f3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0063b2f4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0063b2f5 RET 0x10 */
}
void fn_0063b2ef(X86 *RECOMP_CTX c) {
    {   /* 0063b2ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0063b2f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063b2f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b2f3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0063b2f4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0063b2f5 RET 0x10 */
}
void fn_0063b2f1(X86 *RECOMP_CTX c) {
    {   /* 0063b2f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0063b2f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0063b2f3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0063b2f4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0063b2f5 RET 0x10 */
}