#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);

void omegaEnter(X86*,unsigned);
void fn_005d36a0(X86 *RECOMP_CTX c) {
    {   /* 005d36a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 005d36a1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 005d36a5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 005d36a6 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 005d36aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 005d36ab MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 005d36af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 005d36b0 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 005d36b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d36b5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[5];  /* 005d36b6 MOV EDX,EBP */
    c->r[1] = c->r[3];  /* 005d36b8 MOV ECX,EBX */
    {   /* 005d36ba CALL 0x622b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d36bfu);
        recomp_call(c, 0x622b50u);
        if (c->eip != 0x5d36bfu) return;
    }
    c->eip = 0x5d36bau; recomp_jump(c, 0x5d36bfu); return;
}
void fn_005d36bf(X86 *RECOMP_CTX c) {
    {   /* 005d36bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d36c1u; recomp_jump(c, 0x5d374cu); return; }  /* 005d36c1 JNE 0x5d374c */
    c->eip = 0x5d36c1u; recomp_jump(c, 0x5d36c7u); return;
}
void fn_005d36c7(X86 *RECOMP_CTX c) {
    {   /* 005d36c7 CMP EBP,0x111 */
        uint32_t a_ = c->r[5], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5d36cdu; recomp_jump(c, 0x5d36edu); return; }  /* 005d36cd JE 0x5d36ed */
    c->eip = 0x5d36cdu; recomp_jump(c, 0x5d36cfu); return;
}
void fn_005d36cf(X86 *RECOMP_CTX c) {
    {   /* 005d36cf CMP EBP,0x216 */
        uint32_t a_ = c->r[5], b_ = 0x216u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d36d5u; recomp_jump(c, 0x5d374au); return; }  /* 005d36d5 JNE 0x5d374a */
    c->eip = 0x5d36d5u; recomp_jump(c, 0x5d36d7u); return;
}
void fn_005d36d7(X86 *RECOMP_CTX c) {
    {   /* 005d36d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[7];  /* 005d36d8 MOV EDX,EDI */
    c->r[1] = c->r[3];  /* 005d36da MOV ECX,EBX */
    {   /* 005d36dc CALL 0x776d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d36e1u);
        recomp_call(c, 0x776d80u);
        if (c->eip != 0x5d36e1u) return;
    }
    c->eip = 0x5d36dcu; recomp_jump(c, 0x5d36e1u); return;
}
void fn_005d36e1(X86 *RECOMP_CTX c) {
    {   /* 005d36e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d36e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d36e3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d36e4 AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d36e9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d36ea RET 0x10 */
}
void fn_005d36ed(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 005d36ed MOV ESI,EDI */
    {   /* 005d36ef PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d36f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = shr32_f(c, c->r[6], 0x10u);  /* 005d36f2 SHR ESI,0x10 */
    {   /* 005d36f5 CALL dword ptr [0x7e1474] */
        uint32_t t_ = rd32(0x7e1474u);
        c->r[4] -= 4; wr32(c->r[4], 0x5d36fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x5d36fbu) return;
    }
    c->eip = 0x5d36f5u; recomp_jump(c, 0x5d36fbu); return;
}
void fn_005d36fb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005d36fb MOV ECX,EDI */
    {   /* 005d36fd AND ECX,0xffff */
        uint32_t r_ = (c->r[1] & 0xffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d3703 CMP ECX,0x5ae */
        uint32_t a_ = c->r[1], b_ = 0x5aeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d3709u; recomp_jump(c, 0x5d3738u); return; }  /* 005d3709 JG 0x5d3738 */
    c->eip = 0x5d3709u; recomp_jump(c, 0x5d370bu); return;
}
void fn_005d370b(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x5d370bu; recomp_jump(c, 0x5d3729u); return; }  /* 005d370b JE 0x5d3729 */
    c->eip = 0x5d370bu; recomp_jump(c, 0x5d370du); return;
}
void fn_005d370d(X86 *RECOMP_CTX c) {
    {   /* 005d370d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5d370fu; recomp_jump(c, 0x5d374au); return; }  /* 005d370f JLE 0x5d374a */
    c->eip = 0x5d370fu; recomp_jump(c, 0x5d3711u); return;
}
void fn_005d3711(X86 *RECOMP_CTX c) {
    {   /* 005d3711 CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5d3714u; recomp_jump(c, 0x5d374au); return; }  /* 005d3714 JG 0x5d374a */
    c->eip = 0x5d3714u; recomp_jump(c, 0x5d3716u); return;
}
void fn_005d3716(X86 *RECOMP_CTX c) {
    {   /* 005d3716 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d3718u; recomp_jump(c, 0x5d374au); return; }  /* 005d3718 JNE 0x5d374a */
    c->eip = 0x5d3718u; recomp_jump(c, 0x5d371au); return;
}
void fn_005d371a(X86 *RECOMP_CTX c) {
    {   /* 005d371a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d371b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 005d371c MOV dword ptr [EAX],0x1 */
    {   /* 005d3722 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d3723 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d3725 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d3726 RET 0x10 */
}
void fn_005d3729(X86 *RECOMP_CTX c) {
    {   /* 005d3729 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d372bu; recomp_jump(c, 0x5d374au); return; }  /* 005d372b JNE 0x5d374a */
    c->eip = 0x5d372bu; recomp_jump(c, 0x5d372du); return;
}
void fn_005d372d(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 005d372d MOV dword ptr [EAX],ESI */
    {   /* 005d372f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d3730 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d3731 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d3732 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d3734 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d3735 RET 0x10 */
}
void fn_005d3738(X86 *RECOMP_CTX c) {
    {   /* 005d3738 CMP ECX,0x5af */
        uint32_t a_ = c->r[1], b_ = 0x5afu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d373eu; recomp_jump(c, 0x5d374au); return; }  /* 005d373e JNE 0x5d374a */
    c->eip = 0x5d373eu; recomp_jump(c, 0x5d3740u); return;
}
void fn_005d3740(X86 *RECOMP_CTX c) {
    {   /* 005d3740 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d3742u; recomp_jump(c, 0x5d374au); return; }  /* 005d3742 JNE 0x5d374a */
    c->eip = 0x5d3742u; recomp_jump(c, 0x5d3744u); return;
}
void fn_005d3744(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x2u));  /* 005d3744 MOV dword ptr [EAX],0x2 */
    {   /* 005d374a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d374c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d374d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d374e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d374f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d3750 RET 0x10 */
}
void fn_005d374a(X86 *RECOMP_CTX c) {
    {   /* 005d374a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005d374c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d374d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d374e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d374f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d3750 RET 0x10 */
}
void fn_005d374c(X86 *RECOMP_CTX c) {
    {   /* 005d374c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005d374d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d374e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005d374f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 005d3750 RET 0x10 */
}