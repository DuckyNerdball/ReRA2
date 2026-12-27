#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);

void omegaEnter(X86*,unsigned);
void fn_0065f710(X86 *RECOMP_CTX c) {
    {   /* 0065f710 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0065f711 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0065f715 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0065f716 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0065f71a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0065f71b MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0065f71f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0065f720 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0065f724 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f725 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[7];  /* 0065f726 MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 0065f728 MOV ECX,ESI */
    {   /* 0065f72a CALL 0x622b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x65f72fu);
        recomp_call(c, 0x622b50u);
        if (c->eip != 0x65f72fu) return;
    }
    c->eip = 0x65f72au; recomp_jump(c, 0x65f72fu); return;
}
void fn_0065f72f(X86 *RECOMP_CTX c) {
    {   /* 0065f72f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x65f731u; recomp_jump(c, 0x65f791u); return; }  /* 0065f731 JNE 0x65f791 */
    c->eip = 0x65f731u; recomp_jump(c, 0x65f733u); return;
}
void fn_0065f733(X86 *RECOMP_CTX c) {
    {   /* 0065f733 CMP EDI,0x111 */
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
    if (c->eflags_zf) { c->eip = 0x65f739u; recomp_jump(c, 0x65f76du); return; }  /* 0065f739 JE 0x65f76d */
    c->eip = 0x65f739u; recomp_jump(c, 0x65f73bu); return;
}
void fn_0065f73b(X86 *RECOMP_CTX c) {
    {   /* 0065f73b CMP EDI,0x497 */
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
    if (!c->eflags_zf) { c->eip = 0x65f741u; recomp_jump(c, 0x65f78fu); return; }  /* 0065f741 JNE 0x65f78f */
    c->eip = 0x65f741u; recomp_jump(c, 0x65f743u); return;
}
void fn_0065f743(X86 *RECOMP_CTX c) {
    {   /* 0065f743 PUSH 0x6e7 */
        uint32_t v_ = 0x6e7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f748 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f749 CALL dword ptr [0x7e14a8] */
        uint32_t t_ = rd32(0x7e14a8u);
        c->r[4] -= 4; wr32(c->r[4], 0x65f74fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x65f74fu) return;
    }
    c->eip = 0x65f749u; recomp_jump(c, 0x65f74fu); return;
}
void fn_0065f74f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb04ca0u);  /* 0065f74f MOV ECX,dword ptr [0xb04ca0] */
    {   /* 0065f755 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f756 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f758 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f75d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f75e CALL dword ptr [0x7e14a4] */
        uint32_t t_ = rd32(0x7e14a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x65f764u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x65f764u) return;
    }
    c->eip = 0x65f75eu; recomp_jump(c, 0x65f764u); return;
}
void fn_0065f764(X86 *RECOMP_CTX c) {
    {   /* 0065f764 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f765 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f766 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f767 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f769 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0065f76a RET 0x10 */
}
void fn_0065f76d(X86 *RECOMP_CTX c) {
    {   /* 0065f76d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f76e CALL dword ptr [0x7e13b4] */
        uint32_t t_ = rd32(0x7e13b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x65f774u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x65f774u) return;
    }
    c->eip = 0x65f76eu; recomp_jump(c, 0x65f774u); return;
}
void fn_0065f774(X86 *RECOMP_CTX c) {
    {   /* 0065f774 CMP EAX,0x423 */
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
    if (!c->eflags_zf) { c->eip = 0x65f779u; recomp_jump(c, 0x65f78fu); return; }  /* 0065f779 JNE 0x65f78f */
    c->eip = 0x65f779u; recomp_jump(c, 0x65f77bu); return;
}
void fn_0065f77b(X86 *RECOMP_CTX c) {
    c->r[5] = shr32_f(c, c->r[5], 0x10u);  /* 0065f77b SHR EBP,0x10 */
    if (!c->eflags_zf) { c->eip = 0x65f77eu; recomp_jump(c, 0x65f78fu); return; }  /* 0065f77e JNE 0x65f78f */
    c->eip = 0x65f77eu; recomp_jump(c, 0x65f780u); return;
}
void fn_0065f780(X86 *RECOMP_CTX c) {
    {   /* 0065f780 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f782 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0065f783 CALL dword ptr [0x7e1474] */
        uint32_t t_ = rd32(0x7e1474u);
        c->r[4] -= 4; wr32(c->r[4], 0x65f789u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x65f789u) return;
    }
    c->eip = 0x65f783u; recomp_jump(c, 0x65f789u); return;
}
void fn_0065f789(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x423u));  /* 0065f789 MOV dword ptr [EAX],0x423 */
    {   /* 0065f78f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f791 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f792 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f793 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f794 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0065f795 RET 0x10 */
}
void fn_0065f78f(X86 *RECOMP_CTX c) {
    {   /* 0065f78f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0065f791 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f792 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f793 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f794 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0065f795 RET 0x10 */
}
void fn_0065f791(X86 *RECOMP_CTX c) {
    {   /* 0065f791 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0065f792 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0065f793 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0065f794 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0065f795 RET 0x10 */
}