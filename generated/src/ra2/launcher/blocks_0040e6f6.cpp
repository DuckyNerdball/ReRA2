#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);
void fn_0040e6f6(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e6f6 RET */
}
void fn_0040e6f7(X86 *RECOMP_CTX c) {
    {   /* 0040e6f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e6f9 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e6fa RET */
}
void fn_0040e6fb(X86 *RECOMP_CTX c) {
    {   /* 0040e6fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e6fc XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040e6fe CMP dword ptr [0x417524],EBX */
        uint32_t ad_ = 0x417524u;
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
    {   /* 0040e704 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e705 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x40e706u; recomp_jump(c, 0x40e74au); return; }  /* 0040e706 JNE 0x40e74a */
    c->eip = 0x40e706u; recomp_jump(c, 0x40e708u); return;
}
void fn_0040e708(X86 *RECOMP_CTX c) {
    {   /* 0040e708 PUSH 0x412888 */
        uint32_t v_ = 0x412888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e70d CALL dword ptr [0x41108c] */
        uint32_t t_ = rd32(0x41108cu);
        c->r[4] -= 4; wr32(c->r[4], 0x40e713u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e713u) return;
    }
    c->eip = 0x40e70du; recomp_jump(c, 0x40e713u); return;
}
void fn_0040e713(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0040e713 MOV EDI,EAX */
    {   /* 0040e715 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x40e717u; recomp_jump(c, 0x40e780u); return; }  /* 0040e717 JE 0x40e780 */
    c->eip = 0x40e717u; recomp_jump(c, 0x40e719u); return;
}
void fn_0040e719(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x411084u);  /* 0040e719 MOV ESI,dword ptr [0x411084] */
    {   /* 0040e71f PUSH 0x41287c */
        uint32_t v_ = 0x41287cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e724 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e725 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40e727u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e727u) return;
    }
    c->eip = 0x40e725u; recomp_jump(c, 0x40e727u); return;
}
void fn_0040e727(X86 *RECOMP_CTX c) {
    {   /* 0040e727 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0x417524u, (uint32_t)(c->r[0]));  /* 0040e729 MOV dword ptr [0x417524],EAX */
    if (c->eflags_zf) { c->eip = 0x40e72eu; recomp_jump(c, 0x40e780u); return; }  /* 0040e72e JE 0x40e780 */
    c->eip = 0x40e72eu; recomp_jump(c, 0x40e730u); return;
}
void fn_0040e730(X86 *RECOMP_CTX c) {
    {   /* 0040e730 PUSH 0x41286c */
        uint32_t v_ = 0x41286cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e735 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e736 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40e738u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e738u) return;
    }
    c->eip = 0x40e736u; recomp_jump(c, 0x40e738u); return;
}
void fn_0040e738(X86 *RECOMP_CTX c) {
    {   /* 0040e738 PUSH 0x412858 */
        uint32_t v_ = 0x412858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e73d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0x417528u, (uint32_t)(c->r[0]));  /* 0040e73e MOV dword ptr [0x417528],EAX */
    {   /* 0040e743 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40e745u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e745u) return;
    }
    c->eip = 0x40e743u; recomp_jump(c, 0x40e745u); return;
}
void fn_0040e745(X86 *RECOMP_CTX c) {
    wr32(0x41752cu, (uint32_t)(c->r[0]));  /* 0040e745 MOV dword ptr [0x41752c],EAX */
    c->r[0] = rd32(0x417528u);  /* 0040e74a MOV EAX,dword ptr [0x417528] */
    {   /* 0040e74f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e751u; recomp_jump(c, 0x40e769u); return; }  /* 0040e751 JE 0x40e769 */
    c->eip = 0x40e751u; recomp_jump(c, 0x40e753u); return;
}
void fn_0040e74a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417528u);  /* 0040e74a MOV EAX,dword ptr [0x417528] */
    {   /* 0040e74f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e751u; recomp_jump(c, 0x40e769u); return; }  /* 0040e751 JE 0x40e769 */
    c->eip = 0x40e751u; recomp_jump(c, 0x40e753u); return;
}
void fn_0040e753(X86 *RECOMP_CTX c) {
    {   /* 0040e753 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x40e755u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e755u) return;
    }
    c->eip = 0x40e753u; recomp_jump(c, 0x40e755u); return;
}
void fn_0040e755(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0040e755 MOV EBX,EAX */
    {   /* 0040e757 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e759u; recomp_jump(c, 0x40e769u); return; }  /* 0040e759 JE 0x40e769 */
    c->eip = 0x40e759u; recomp_jump(c, 0x40e75bu); return;
}
void fn_0040e75b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x41752cu);  /* 0040e75b MOV EAX,dword ptr [0x41752c] */
    {   /* 0040e760 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40e762u; recomp_jump(c, 0x40e769u); return; }  /* 0040e762 JE 0x40e769 */
    c->eip = 0x40e762u; recomp_jump(c, 0x40e764u); return;
}
void fn_0040e764(X86 *RECOMP_CTX c) {
    {   /* 0040e764 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e765 CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x40e767u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e767u) return;
    }
    c->eip = 0x40e765u; recomp_jump(c, 0x40e767u); return;
}
void fn_0040e767(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0040e767 MOV EBX,EAX */
    {   /* 0040e769 PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e76d PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e771 PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e775 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e776 CALL dword ptr [0x417524] */
        uint32_t t_ = rd32(0x417524u);
        c->r[4] -= 4; wr32(c->r[4], 0x40e77cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e77cu) return;
    }
    c->eip = 0x40e776u; recomp_jump(c, 0x40e77cu); return;
}
void fn_0040e769(X86 *RECOMP_CTX c) {
    {   /* 0040e769 PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e76d PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e771 PUSH dword ptr [ESP + 0x18] */
        uint32_t v_ = rd32((c->r[4] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e775 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040e776 CALL dword ptr [0x417524] */
        uint32_t t_ = rd32(0x417524u);
        c->r[4] -= 4; wr32(c->r[4], 0x40e77cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40e77cu) return;
    }
    c->eip = 0x40e776u; recomp_jump(c, 0x40e77cu); return;
}
void fn_0040e77c(X86 *RECOMP_CTX c) {
    {   /* 0040e77c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040e77d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040e77e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040e77f RET */
}
void fn_0040e780(X86 *RECOMP_CTX c) {
    {   /* 0040e780 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40e782u; recomp_jump(c, 0x40e77cu); return;  /* 0040e782 JMP 0x40e77c */
}
void fn_0040f1fb(X86 *RECOMP_CTX c) {
    {   /* 0040f1fb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f1fc MOV EBP,ESP */
    c->r[0] = 0x1000u;  /* 0040f1fe MOV EAX,0x1000 */
    {   /* 0040f203 CALL 0x407850 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f208u);
        recomp_call(c, 0x407850u);
        if (c->eip != 0x40f208u) return;
    }
    c->eip = 0x40f203u; recomp_jump(c, 0x40f208u); return;
}
void fn_0040f208(X86 *RECOMP_CTX c) {
    {   /* 0040f208 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0040f209 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0040f20c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f20d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f20f CMP EBX,dword ptr [0x417660] */
        uint32_t a_ = c->r[3], b_ = rd32(0x417660u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f215u; recomp_jump(c, 0x40f330u); return; }  /* 0040f215 JAE 0x40f330 */
    c->eip = 0x40f215u; recomp_jump(c, 0x40f21bu); return;
}
void fn_0040f21b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0040f21b MOV EAX,EBX */
    c->r[1] = c->r[3];  /* 0040f21d MOV ECX,EBX */
    c->r[0] = sar32_f(c, c->r[0], 0x5u);  /* 0040f21f SAR EAX,0x5 */
    {   /* 0040f222 AND ECX,0x1f */
        uint32_t r_ = (c->r[1] & 0x1fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] * 4u + 0x417560u));  /* 0040f225 MOV EAX,dword ptr [EAX*0x4 + 0x417560] */
    {   /* 0040f22c TEST byte ptr [EAX + ECX*0x8 + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[0] + c->r[1] * 8u + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f231u; recomp_jump(c, 0x40f330u); return; }  /* 0040f231 JE 0x40f330 */
    c->eip = 0x40f231u; recomp_jump(c, 0x40f237u); return;
}
void fn_0040f237(X86 *RECOMP_CTX c) {
    {   /* 0040f237 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f239 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f23a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f23b CALL 0x40d9d8 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f240u);
        recomp_call(c, 0x40d9d8u);
        if (c->eip != 0x40f240u) return;
    }
    c->eip = 0x40f23bu; recomp_jump(c, 0x40f240u); return;
}
void fn_0040f240(X86 *RECOMP_CTX c) {
    {   /* 0040f240 ADD ESP,0xc */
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
    {   /* 0040f243 CMP EAX,-0x1 */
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0040f246 MOV dword ptr [EBP + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x40f249u; recomp_jump(c, 0x40f33au); return; }  /* 0040f249 JE 0x40f33a */
    c->eip = 0x40f249u; recomp_jump(c, 0x40f24fu); return;
}
void fn_0040f24f(X86 *RECOMP_CTX c) {
    {   /* 0040f24f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f251 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f252 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f253 CALL 0x40d9d8 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f258u);
        recomp_call(c, 0x40d9d8u);
        if (c->eip != 0x40f258u) return;
    }
    c->eip = 0x40f253u; recomp_jump(c, 0x40f258u); return;
}
void fn_0040f258(X86 *RECOMP_CTX c) {
    {   /* 0040f258 ADD ESP,0xc */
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
    {   /* 0040f25b CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x40f25eu; recomp_jump(c, 0x40f33au); return; }  /* 0040f25e JE 0x40f33a */
    c->eip = 0x40f25eu; recomp_jump(c, 0x40f264u); return;
}
void fn_0040f264(X86 *RECOMP_CTX c) {
    {   /* 0040f264 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 0040f265 MOV EDI,dword ptr [EBP + 0xc] */
    {   /* 0040f268 SUB EDI,EAX */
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
    {   /* 0040f26a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f26cu; recomp_jump(c, 0x40f2ddu); return; }  /* 0040f26c JLE 0x40f2dd */
    c->eip = 0x40f26cu; recomp_jump(c, 0x40f26eu); return;
}
void fn_0040f26e(X86 *RECOMP_CTX c) {
    {   /* 0040f26e PUSH 0x1000 */
        uint32_t v_ = 0x1000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffff000u);  /* 0040f273 LEA EAX,dword ptr [EBP + -0x1000] */
    {   /* 0040f279 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f27a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f27b CALL 0x40d2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f280u);
        recomp_call(c, 0x40d2d0u);
        if (c->eip != 0x40f280u) return;
    }
    c->eip = 0x40f27bu; recomp_jump(c, 0x40f280u); return;
}
void fn_0040f280(X86 *RECOMP_CTX c) {
    {   /* 0040f280 PUSH 0x8000 */
        uint32_t v_ = 0x8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f285 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f286 CALL 0x40f65a */
        c->r[4] -= 4; wr32(c->r[4], 0x40f28bu);
        recomp_call(c, 0x40f65au);
        if (c->eip != 0x40f28bu) return;
    }
    c->eip = 0x40f286u; recomp_jump(c, 0x40f28bu); return;
}
void fn_0040f28b(X86 *RECOMP_CTX c) {
    {   /* 0040f28b ADD ESP,0x14 */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0040f28e MOV dword ptr [EBP + 0xc],EAX */
    c->r[0] = 0x1000u;  /* 0040f291 MOV EAX,0x1000 */
    {   /* 0040f296 CMP EDI,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f298u; recomp_jump(c, 0x40f29cu); return; }  /* 0040f298 JGE 0x40f29c */
    c->eip = 0x40f298u; recomp_jump(c, 0x40f29au); return;
}
void fn_0040f291(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1000u;  /* 0040f291 MOV EAX,0x1000 */
    {   /* 0040f296 CMP EDI,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f298u; recomp_jump(c, 0x40f29cu); return; }  /* 0040f298 JGE 0x40f29c */
    c->eip = 0x40f298u; recomp_jump(c, 0x40f29au); return;
}
void fn_0040f29a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0040f29a MOV EAX,EDI */
    {   /* 0040f29c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffff000u);  /* 0040f29d LEA EAX,dword ptr [EBP + -0x1000] */
    {   /* 0040f2a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a5 CALL 0x40c92b */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2aau);
        recomp_call(c, 0x40c92bu);
        if (c->eip != 0x40f2aau) return;
    }
    c->eip = 0x40f2a5u; recomp_jump(c, 0x40f2aau); return;
}
void fn_0040f29c(X86 *RECOMP_CTX c) {
    {   /* 0040f29c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xfffff000u);  /* 0040f29d LEA EAX,dword ptr [EBP + -0x1000] */
    {   /* 0040f2a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2a5 CALL 0x40c92b */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2aau);
        recomp_call(c, 0x40c92bu);
        if (c->eip != 0x40f2aau) return;
    }
    c->eip = 0x40f2a5u; recomp_jump(c, 0x40f2aau); return;
}
void fn_0040f2aa(X86 *RECOMP_CTX c) {
    {   /* 0040f2aa ADD ESP,0xc */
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
    {   /* 0040f2ad CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x40f2b0u; recomp_jump(c, 0x40f2bau); return; }  /* 0040f2b0 JE 0x40f2ba */
    c->eip = 0x40f2b0u; recomp_jump(c, 0x40f2b2u); return;
}
void fn_0040f2b2(X86 *RECOMP_CTX c) {
    {   /* 0040f2b2 SUB EDI,EAX */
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
    {   /* 0040f2b4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f2b6u; recomp_jump(c, 0x40f2d0u); return; }  /* 0040f2b6 JLE 0x40f2d0 */
    c->eip = 0x40f2b6u; recomp_jump(c, 0x40f2b8u); return;
}
void fn_0040f2b8(X86 *RECOMP_CTX c) {
    c->eip = 0x40f2b8u; recomp_jump(c, 0x40f291u); return;  /* 0040f2b8 JMP 0x40f291 */
}
void fn_0040f2ba(X86 *RECOMP_CTX c) {
    {   /* 0040f2ba CMP dword ptr [0x417204],0x5 */
        uint32_t ad_ = 0x417204u;
        uint32_t a_ = rd32(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f2c1u; recomp_jump(c, 0x40f2cdu); return; }  /* 0040f2c1 JNE 0x40f2cd */
    c->eip = 0x40f2c1u; recomp_jump(c, 0x40f2c3u); return;
}
void fn_0040f2c3(X86 *RECOMP_CTX c) {
    wr32(0x417200u, (uint32_t)(0xdu));  /* 0040f2c3 MOV dword ptr [0x417200],0xd */
    {   /* 0040f2cd OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f2d0 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d4 CALL 0x40f65a */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2d9u);
        recomp_call(c, 0x40f65au);
        if (c->eip != 0x40f2d9u) return;
    }
    c->eip = 0x40f2d4u; recomp_jump(c, 0x40f2d9u); return;
}
void fn_0040f2cd(X86 *RECOMP_CTX c) {
    {   /* 0040f2cd OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f2d0 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d4 CALL 0x40f65a */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2d9u);
        recomp_call(c, 0x40f65au);
        if (c->eip != 0x40f2d9u) return;
    }
    c->eip = 0x40f2d4u; recomp_jump(c, 0x40f2d9u); return;
}
void fn_0040f2d0(X86 *RECOMP_CTX c) {
    {   /* 0040f2d0 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2d4 CALL 0x40f65a */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2d9u);
        recomp_call(c, 0x40f65au);
        if (c->eip != 0x40f2d9u) return;
    }
    c->eip = 0x40f2d4u; recomp_jump(c, 0x40f2d9u); return;
}
void fn_0040f2d9(X86 *RECOMP_CTX c) {
    {   /* 0040f2d9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f2da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x40f2dbu; recomp_jump(c, 0x40f31du); return;  /* 0040f2db JMP 0x40f31d */
}
void fn_0040f2dd(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40f2ddu; recomp_jump(c, 0x40f31du); return; }  /* 0040f2dd JGE 0x40f31d */
    c->eip = 0x40f2ddu; recomp_jump(c, 0x40f2dfu); return;
}
void fn_0040f2df(X86 *RECOMP_CTX c) {
    {   /* 0040f2df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e1 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2e5 CALL 0x40d9d8 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2eau);
        recomp_call(c, 0x40d9d8u);
        if (c->eip != 0x40f2eau) return;
    }
    c->eip = 0x40f2e5u; recomp_jump(c, 0x40f2eau); return;
}
void fn_0040f2ea(X86 *RECOMP_CTX c) {
    {   /* 0040f2ea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2eb CALL 0x40dd6b */
        c->r[4] -= 4; wr32(c->r[4], 0x40f2f0u);
        recomp_call(c, 0x40dd6bu);
        if (c->eip != 0x40f2f0u) return;
    }
    c->eip = 0x40f2ebu; recomp_jump(c, 0x40f2f0u); return;
}
void fn_0040f2f0(X86 *RECOMP_CTX c) {
    {   /* 0040f2f0 ADD ESP,0x10 */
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
    {   /* 0040f2f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f2f4 CALL dword ptr [0x411134] */
        uint32_t t_ = rd32(0x411134u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f2fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f2fau) return;
    }
    c->eip = 0x40f2f4u; recomp_jump(c, 0x40f2fau); return;
}
void fn_0040f2fa(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040f2fa MOV ESI,EAX */
    {   /* 0040f2fc NEG ESI */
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
    {   /* 0040f2fe SBB ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f300 NEG ESI */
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
    {   /* 0040f302 DEC ESI */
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
    {   /* 0040f303 CMP ESI,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x40f306u; recomp_jump(c, 0x40f31du); return; }  /* 0040f306 JNE 0x40f31d */
    c->eip = 0x40f306u; recomp_jump(c, 0x40f308u); return;
}
void fn_0040f308(X86 *RECOMP_CTX c) {
    wr32(0x417200u, (uint32_t)(0xdu));  /* 0040f308 MOV dword ptr [0x417200],0xd */
    {   /* 0040f312 CALL dword ptr [0x411144] */
        uint32_t t_ = rd32(0x411144u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f318u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f318u) return;
    }
    c->eip = 0x40f312u; recomp_jump(c, 0x40f318u); return;
}
void fn_0040f318(X86 *RECOMP_CTX c) {
    wr32(0x417204u, (uint32_t)(c->r[0]));  /* 0040f318 MOV dword ptr [0x417204],EAX */
    {   /* 0040f31d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f31f PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f322 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f323 CALL 0x40d9d8 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f328u);
        recomp_call(c, 0x40d9d8u);
        if (c->eip != 0x40f328u) return;
    }
    c->eip = 0x40f323u; recomp_jump(c, 0x40f328u); return;
}
void fn_0040f31d(X86 *RECOMP_CTX c) {
    {   /* 0040f31d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f31f PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f322 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f323 CALL 0x40d9d8 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f328u);
        recomp_call(c, 0x40d9d8u);
        if (c->eip != 0x40f328u) return;
    }
    c->eip = 0x40f323u; recomp_jump(c, 0x40f328u); return;
}
void fn_0040f328(X86 *RECOMP_CTX c) {
    {   /* 0040f328 ADD ESP,0xc */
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
    c->r[0] = c->r[6];  /* 0040f32b MOV EAX,ESI */
    {   /* 0040f32d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x40f32eu; recomp_jump(c, 0x40f33du); return;  /* 0040f32e JMP 0x40f33d */
}
void fn_0040f330(X86 *RECOMP_CTX c) {
    wr32(0x417200u, (uint32_t)(0x9u));  /* 0040f330 MOV dword ptr [0x417200],0x9 */
    {   /* 0040f33a OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f33d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f33e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f33f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f340 RET */
}
void fn_0040f33a(X86 *RECOMP_CTX c) {
    {   /* 0040f33a OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f33d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f33e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f33f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f340 RET */
}
void fn_0040f33d(X86 *RECOMP_CTX c) {
    {   /* 0040f33d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f33e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f33f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f340 RET */
}
void fn_0040f341(X86 *RECOMP_CTX c) {
    {   /* 0040f341 CMP dword ptr [0x4188c8],0x0 */
        uint32_t ad_ = 0x4188c8u;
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
    {   /* 0040f348 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f349 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x417228u);  /* 0040f34a MOV ESI,dword ptr [0x417228] */
    {   /* 0040f350 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x40f351u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f351 JE 0x40f3b8 */
    c->eip = 0x40f351u; recomp_jump(c, 0x40f353u); return;
}
void fn_0040f353(X86 *RECOMP_CTX c) {
    {   /* 0040f353 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f355u; recomp_jump(c, 0x40f372u); return; }  /* 0040f355 JNE 0x40f372 */
    c->eip = 0x40f355u; recomp_jump(c, 0x40f357u); return;
}
void fn_0040f357(X86 *RECOMP_CTX c) {
    {   /* 0040f357 CMP dword ptr [0x417230],ESI */
        uint32_t ad_ = 0x417230u;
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
    if (c->eflags_zf) { c->eip = 0x40f35du; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f35d JE 0x40f3b8 */
    c->eip = 0x40f35du; recomp_jump(c, 0x40f35fu); return;
}
void fn_0040f35f(X86 *RECOMP_CTX c) {
    {   /* 0040f35f CALL 0x40f70f */
        c->r[4] -= 4; wr32(c->r[4], 0x40f364u);
        recomp_call(c, 0x40f70fu);
        if (c->eip != 0x40f364u) return;
    }
    c->eip = 0x40f35fu; recomp_jump(c, 0x40f364u); return;
}
void fn_0040f364(X86 *RECOMP_CTX c) {
    {   /* 0040f364 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f366u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f366 JNE 0x40f3b8 */
    c->eip = 0x40f366u; recomp_jump(c, 0x40f368u); return;
}
void fn_0040f368(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0x417228u);  /* 0040f368 MOV ESI,dword ptr [0x417228] */
    {   /* 0040f36e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f370u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f370 JE 0x40f3b8 */
    c->eip = 0x40f370u; recomp_jump(c, 0x40f372u); return;
}
void fn_0040f372(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0040f372 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0040f376 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f378u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f378 JE 0x40f3b8 */
    c->eip = 0x40f378u; recomp_jump(c, 0x40f37au); return;
}
void fn_0040f37a(X86 *RECOMP_CTX c) {
    {   /* 0040f37a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f37b CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f380u);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40f380u) return;
    }
    c->eip = 0x40f37bu; recomp_jump(c, 0x40f380u); return;
}
void fn_0040f380(X86 *RECOMP_CTX c) {
    {   /* 0040f380 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[7] = c->r[0];  /* 0040f381 MOV EDI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0040f383 MOV EAX,dword ptr [ESI] */
    {   /* 0040f385 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f387u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f387 JE 0x40f3b8 */
    c->eip = 0x40f387u; recomp_jump(c, 0x40f389u); return;
}
void fn_0040f383(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f383 MOV EAX,dword ptr [ESI] */
    {   /* 0040f385 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f387u; recomp_jump(c, 0x40f3b8u); return; }  /* 0040f387 JE 0x40f3b8 */
    c->eip = 0x40f387u; recomp_jump(c, 0x40f389u); return;
}
void fn_0040f389(X86 *RECOMP_CTX c) {
    {   /* 0040f389 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f38a CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f38fu);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40f38fu) return;
    }
    c->eip = 0x40f38au; recomp_jump(c, 0x40f38fu); return;
}
void fn_0040f38f(X86 *RECOMP_CTX c) {
    {   /* 0040f38f CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f391 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f392u; recomp_jump(c, 0x40f3abu); return; }  /* 0040f392 JBE 0x40f3ab */
    c->eip = 0x40f392u; recomp_jump(c, 0x40f394u); return;
}
void fn_0040f394(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f394 MOV EAX,dword ptr [ESI] */
    {   /* 0040f396 CMP byte ptr [EAX + EDI*0x1],0x3d */
        uint32_t ad_ = (c->r[0] + c->r[7]);
        uint32_t a_ = rd8(ad_), b_ = 0x3du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f39au; recomp_jump(c, 0x40f3abu); return; }  /* 0040f39a JNE 0x40f3ab */
    c->eip = 0x40f39au; recomp_jump(c, 0x40f39cu); return;
}
void fn_0040f39c(X86 *RECOMP_CTX c) {
    {   /* 0040f39c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f39d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f39e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f39f CALL 0x40f6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f3a4u);
        recomp_call(c, 0x40f6d0u);
        if (c->eip != 0x40f3a4u) return;
    }
    c->eip = 0x40f39fu; recomp_jump(c, 0x40f3a4u); return;
}
void fn_0040f3a4(X86 *RECOMP_CTX c) {
    {   /* 0040f3a4 ADD ESP,0xc */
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
    {   /* 0040f3a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f3a9u; recomp_jump(c, 0x40f3b0u); return; }  /* 0040f3a9 JE 0x40f3b0 */
    c->eip = 0x40f3a9u; recomp_jump(c, 0x40f3abu); return;
}
void fn_0040f3ab(X86 *RECOMP_CTX c) {
    {   /* 0040f3ab ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    c->eip = 0x40f3aeu; recomp_jump(c, 0x40f383u); return;  /* 0040f3ae JMP 0x40f383 */
}
void fn_0040f3b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040f3b0 MOV EAX,dword ptr [ESI] */
    c->r[0] = (c->r[0] + c->r[7] + 0x1u);  /* 0040f3b2 LEA EAX,dword ptr [EAX + EDI*0x1 + 0x1] */
    c->eip = 0x40f3b6u; recomp_jump(c, 0x40f3bau); return;  /* 0040f3b6 JMP 0x40f3ba */
}
void fn_0040f3b8(X86 *RECOMP_CTX c) {
    {   /* 0040f3b8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f3ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f3bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f3bc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f3bd RET */
}
void fn_0040f3ba(X86 *RECOMP_CTX c) {
    {   /* 0040f3ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f3bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f3bc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f3bd RET */
}
void fn_0040f65a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040f65a MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040f65e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f65f CMP EAX,dword ptr [0x417660] */
        uint32_t a_ = c->r[0], b_ = rd32(0x417660u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x40f665u; recomp_jump(c, 0x40f6c1u); return; }  /* 0040f665 JAE 0x40f6c1 */
    c->eip = 0x40f665u; recomp_jump(c, 0x40f667u); return;
}
void fn_0040f667(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0040f667 MOV ECX,EAX */
    {   /* 0040f669 AND EAX,0x1f */
        uint32_t r_ = (c->r[0] & 0x1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = sar32_f(c, c->r[1], 0x5u);  /* 0040f66c SAR ECX,0x5 */
    c->r[1] = rd32((c->r[1] * 4u + 0x417560u));  /* 0040f66f MOV ECX,dword ptr [ECX*0x4 + 0x417560] */
    c->r[2] = (c->r[1] + c->r[0] * 8u + 0x4u);  /* 0040f676 LEA EDX,dword ptr [ECX + EAX*0x8 + 0x4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + c->r[0] * 8u + 0x4u))) & 0xffu);  /* 0040f67a MOV CL,byte ptr [ECX + EAX*0x8 + 0x4] */
    {   /* 0040f67e TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f681u; recomp_jump(c, 0x40f6c1u); return; }  /* 0040f681 JE 0x40f6c1 */
    c->eip = 0x40f681u; recomp_jump(c, 0x40f683u); return;
}
void fn_0040f683(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[1]) & 0xffu);  /* 0040f683 MOV AL,CL */
    c->r[6] = 0x8000u;  /* 0040f685 MOV ESI,0x8000 */
    {   /* 0040f68a AND EAX,0x80 */
        uint32_t r_ = (c->r[0] & 0x80u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f68f CMP dword ptr [ESP + 0xc],ESI */
        uint32_t ad_ = (c->r[4] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x40f693u; recomp_jump(c, 0x40f69au); return; }  /* 0040f693 JNE 0x40f69a */
    c->eip = 0x40f693u; recomp_jump(c, 0x40f695u); return;
}
void fn_0040f695(X86 *RECOMP_CTX c) {
    {   /* 0040f695 AND CL,0x7f */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x7fu) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f698u; recomp_jump(c, 0x40f6a7u); return;  /* 0040f698 JMP 0x40f6a7 */
}
void fn_0040f69a(X86 *RECOMP_CTX c) {
    {   /* 0040f69a CMP dword ptr [ESP + 0xc],0x4000 */
        uint32_t ad_ = (c->r[4] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x4000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f6a2u; recomp_jump(c, 0x40f6b5u); return; }  /* 0040f6a2 JNE 0x40f6b5 */
    c->eip = 0x40f6a2u; recomp_jump(c, 0x40f6a4u); return;
}
void fn_0040f6a4(X86 *RECOMP_CTX c) {
    {   /* 0040f6a4 OR CL,0x80 */
        uint32_t r_ = ((uint8_t)c->r[1] | 0x80u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6a7 NEG EAX */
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
    {   /* 0040f6a9 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 0040f6ab MOV byte ptr [EDX],CL */
    {   /* 0040f6ad AND AX,0xc000 */
        uint32_t r_ = ((uint16_t)c->r[0] & 0xc000u) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6b1 ADD EAX,ESI */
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
    {   /* 0040f6b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6b4 RET */
}
void fn_0040f6a7(X86 *RECOMP_CTX c) {
    {   /* 0040f6a7 NEG EAX */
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
    {   /* 0040f6a9 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 0040f6ab MOV byte ptr [EDX],CL */
    {   /* 0040f6ad AND AX,0xc000 */
        uint32_t r_ = ((uint16_t)c->r[0] & 0xc000u) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6b1 ADD EAX,ESI */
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
    {   /* 0040f6b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6b4 RET */
}
void fn_0040f6b5(X86 *RECOMP_CTX c) {
    wr32(0x417200u, (uint32_t)(0x16u));  /* 0040f6b5 MOV dword ptr [0x417200],0x16 */
    c->eip = 0x40f6bfu; recomp_jump(c, 0x40f6cbu); return;  /* 0040f6bf JMP 0x40f6cb */
}
void fn_0040f6c1(X86 *RECOMP_CTX c) {
    wr32(0x417200u, (uint32_t)(0x9u));  /* 0040f6c1 MOV dword ptr [0x417200],0x9 */
    {   /* 0040f6cb OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6cf RET */
}
void fn_0040f6cb(X86 *RECOMP_CTX c) {
    {   /* 0040f6cb OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6cf RET */
}
void fn_0040f6d0(X86 *RECOMP_CTX c) {
    {   /* 0040f6d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f6d1 MOV EBP,ESP */
    {   /* 0040f6d3 CMP dword ptr [EBP + 0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x40f6d7u; recomp_jump(c, 0x40f6ddu); return; }  /* 0040f6d7 JNE 0x40f6dd */
    c->eip = 0x40f6d7u; recomp_jump(c, 0x40f6d9u); return;
}
void fn_0040f6d9(X86 *RECOMP_CTX c) {
    {   /* 0040f6d9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f6db POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f6dc RET */
}
void fn_0040f6dd(X86 *RECOMP_CTX c) {
    {   /* 0040f6dd PUSH dword ptr [0x417664] */
        uint32_t v_ = rd32(0x417664u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6e3 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6e6 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6e9 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6ec PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6f1 PUSH dword ptr [0x417884] */
        uint32_t v_ = rd32(0x417884u);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f6f7 CALL 0x40f77d */
        c->r[4] -= 4; wr32(c->r[4], 0x40f6fcu);
        recomp_call(c, 0x40f77du);
        if (c->eip != 0x40f6fcu) return;
    }
    c->eip = 0x40f6f7u; recomp_jump(c, 0x40f6fcu); return;
}
void fn_0040f6fc(X86 *RECOMP_CTX c) {
    {   /* 0040f6fc ADD ESP,0x1c */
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
    {   /* 0040f6ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f701u; recomp_jump(c, 0x40f70au); return; }  /* 0040f701 JNE 0x40f70a */
    c->eip = 0x40f701u; recomp_jump(c, 0x40f703u); return;
}
void fn_0040f703(X86 *RECOMP_CTX c) {
    c->r[0] = 0x7fffffffu;  /* 0040f703 MOV EAX,0x7fffffff */
    {   /* 0040f708 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f709 RET */
}
void fn_0040f70a(X86 *RECOMP_CTX c) {
    {   /* 0040f70a ADD EAX,-0x2 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffeu;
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
    {   /* 0040f70d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f70e RET */
}
void fn_0040f70f(X86 *RECOMP_CTX c) {
    {   /* 0040f70f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f710 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f711 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f712 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x417230u);  /* 0040f713 MOV ESI,dword ptr [0x417230] */
    {   /* 0040f719 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f71a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0040f71c MOV EAX,dword ptr [ESI] */
    {   /* 0040f71e CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f720u; recomp_jump(c, 0x40f770u); return; }  /* 0040f720 JE 0x40f770 */
    c->eip = 0x40f720u; recomp_jump(c, 0x40f722u); return;
}
void fn_0040f722(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x411148u);  /* 0040f722 MOV EBX,dword ptr [0x411148] */
    {   /* 0040f728 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f729 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f730 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f732 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x40f734u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f734u) return;
    }
    c->eip = 0x40f732u; recomp_jump(c, 0x40f734u); return;
}
void fn_0040f728(X86 *RECOMP_CTX c) {
    {   /* 0040f728 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f729 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f72f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f730 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f732 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x40f734u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f734u) return;
    }
    c->eip = 0x40f732u; recomp_jump(c, 0x40f734u); return;
}
void fn_0040f734(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0040f734 MOV EBP,EAX */
    {   /* 0040f736 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f738u; recomp_jump(c, 0x40f778u); return; }  /* 0040f738 JE 0x40f778 */
    c->eip = 0x40f738u; recomp_jump(c, 0x40f73au); return;
}
void fn_0040f73a(X86 *RECOMP_CTX c) {
    {   /* 0040f73a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f73b CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f740u);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40f740u) return;
    }
    c->eip = 0x40f73bu; recomp_jump(c, 0x40f740u); return;
}
void fn_0040f740(X86 *RECOMP_CTX c) {
    {   /* 0040f740 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f742 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0040f743 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x40f747u; recomp_jump(c, 0x40f778u); return; }  /* 0040f747 JE 0x40f778 */
    c->eip = 0x40f747u; recomp_jump(c, 0x40f749u); return;
}
void fn_0040f749(X86 *RECOMP_CTX c) {
    {   /* 0040f749 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f74a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f74b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f74c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f74d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f74f PUSH dword ptr [ESI] */
        uint32_t v_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f751 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f752 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f754 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x40f756u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f756u) return;
    }
    c->eip = 0x40f754u; recomp_jump(c, 0x40f756u); return;
}
void fn_0040f756(X86 *RECOMP_CTX c) {
    {   /* 0040f756 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f758u; recomp_jump(c, 0x40f778u); return; }  /* 0040f758 JE 0x40f778 */
    c->eip = 0x40f758u; recomp_jump(c, 0x40f75au); return;
}
void fn_0040f75a(X86 *RECOMP_CTX c) {
    {   /* 0040f75a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f75b PUSH dword ptr [ESP + 0x14] */
        uint32_t v_ = rd32((c->r[4] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f75f CALL 0x40fa25 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f764u);
        recomp_call(c, 0x40fa25u);
        if (c->eip != 0x40f764u) return;
    }
    c->eip = 0x40f75fu; recomp_jump(c, 0x40f764u); return;
}
void fn_0040f764(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0040f764 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0040f767 ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 0040f76a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f76b CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f76d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40f76eu; recomp_jump(c, 0x40f728u); return; }  /* 0040f76e JNE 0x40f728 */
    c->eip = 0x40f76eu; recomp_jump(c, 0x40f770u); return;
}
void fn_0040f770(X86 *RECOMP_CTX c) {
    {   /* 0040f770 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f772 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f773 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f774 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f775 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f776 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f777 RET */
}
void fn_0040f772(X86 *RECOMP_CTX c) {
    {   /* 0040f772 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f773 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f774 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040f775 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040f776 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f777 RET */
}
void fn_0040f778(X86 *RECOMP_CTX c) {
    {   /* 0040f778 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f77bu; recomp_jump(c, 0x40f772u); return;  /* 0040f77b JMP 0x40f772 */
}
void fn_0040f77d(X86 *RECOMP_CTX c) {
    {   /* 0040f77d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040f77e MOV EBP,ESP */
    {   /* 0040f780 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f782 PUSH 0x4128b8 */
        uint32_t v_ = 0x4128b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f787 PUSH 0x40c5e4 */
        uint32_t v_ = 0x40c5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0040f78c MOV EAX,dword ptr FS:[0x0] */
    {   /* 0040f792 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0040f793 MOV dword ptr FS:[0x0],ESP */
    {   /* 0040f79a SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0040f79d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f79e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f79f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 0040f7a0 MOV dword ptr [EBP + -0x18],ESP */
    {   /* 0040f7a3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f7a5 CMP dword ptr [0x417548],EBX */
        uint32_t ad_ = 0x417548u;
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
    {   /* 0040f7ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7ad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40f7aeu; recomp_jump(c, 0x40f7f0u); return; }  /* 0040f7ae JNE 0x40f7f0 */
    c->eip = 0x40f7aeu; recomp_jump(c, 0x40f7b0u); return;
}
void fn_0040f7b0(X86 *RECOMP_CTX c) {
    {   /* 0040f7b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x41245cu;  /* 0040f7b1 MOV EAX,0x41245c */
    {   /* 0040f7b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7ba PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7bb CALL dword ptr [0x4110b0] */
        uint32_t t_ = rd32(0x4110b0u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f7c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f7c1u) return;
    }
    c->eip = 0x40f7bbu; recomp_jump(c, 0x40f7c1u); return;
}
void fn_0040f7c1(X86 *RECOMP_CTX c) {
    {   /* 0040f7c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f7c3u; recomp_jump(c, 0x40f7cdu); return; }  /* 0040f7c3 JE 0x40f7cd */
    c->eip = 0x40f7c3u; recomp_jump(c, 0x40f7c5u); return;
}
void fn_0040f7c5(X86 *RECOMP_CTX c) {
    wr32(0x417548u, (uint32_t)(c->r[7]));  /* 0040f7c5 MOV dword ptr [0x417548],EDI */
    c->eip = 0x40f7cbu; recomp_jump(c, 0x40f7f0u); return;  /* 0040f7cb JMP 0x40f7f0 */
}
void fn_0040f7cd(X86 *RECOMP_CTX c) {
    {   /* 0040f7cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x412458u;  /* 0040f7ce MOV EAX,0x412458 */
    {   /* 0040f7d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7d8 CALL dword ptr [0x4110b4] */
        uint32_t t_ = rd32(0x4110b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f7deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f7deu) return;
    }
    c->eip = 0x40f7d8u; recomp_jump(c, 0x40f7deu); return;
}
void fn_0040f7de(X86 *RECOMP_CTX c) {
    {   /* 0040f7de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f7e0u; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f7e0 JE 0x40f9e6 */
    c->eip = 0x40f7e0u; recomp_jump(c, 0x40f7e6u); return;
}
void fn_0040f7e6(X86 *RECOMP_CTX c) {
    wr32(0x417548u, (uint32_t)(0x2u));  /* 0040f7e6 MOV dword ptr [0x417548],0x2 */
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 0040f7f0 MOV ESI,dword ptr [EBP + 0x14] */
    {   /* 0040f7f3 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f7f5u; recomp_jump(c, 0x40f807u); return; }  /* 0040f7f5 JLE 0x40f807 */
    c->eip = 0x40f7f5u; recomp_jump(c, 0x40f7f7u); return;
}
void fn_0040f7f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 0040f7f0 MOV ESI,dword ptr [EBP + 0x14] */
    {   /* 0040f7f3 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f7f5u; recomp_jump(c, 0x40f807u); return; }  /* 0040f7f5 JLE 0x40f807 */
    c->eip = 0x40f7f5u; recomp_jump(c, 0x40f7f7u); return;
}
void fn_0040f7f7(X86 *RECOMP_CTX c) {
    {   /* 0040f7f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7f8 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f7fb CALL 0x40f9fa */
        c->r[4] -= 4; wr32(c->r[4], 0x40f800u);
        recomp_call(c, 0x40f9fau);
        if (c->eip != 0x40f800u) return;
    }
    c->eip = 0x40f7fbu; recomp_jump(c, 0x40f800u); return;
}
void fn_0040f800(X86 *RECOMP_CTX c) {
    {   /* 0040f800 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f801 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[6] = c->r[0];  /* 0040f802 MOV ESI,EAX */
    wr32((c->r[5] + 0x14u), (uint32_t)(c->r[6]));  /* 0040f804 MOV dword ptr [EBP + 0x14],ESI */
    {   /* 0040f807 CMP dword ptr [EBP + 0x1c],EBX */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f80au; recomp_jump(c, 0x40f81cu); return; }  /* 0040f80a JLE 0x40f81c */
    c->eip = 0x40f80au; recomp_jump(c, 0x40f80cu); return;
}
void fn_0040f807(X86 *RECOMP_CTX c) {
    {   /* 0040f807 CMP dword ptr [EBP + 0x1c],EBX */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f80au; recomp_jump(c, 0x40f81cu); return; }  /* 0040f80a JLE 0x40f81c */
    c->eip = 0x40f80au; recomp_jump(c, 0x40f80cu); return;
}
void fn_0040f80c(X86 *RECOMP_CTX c) {
    {   /* 0040f80c PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f80f PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f812 CALL 0x40f9fa */
        c->r[4] -= 4; wr32(c->r[4], 0x40f817u);
        recomp_call(c, 0x40f9fau);
        if (c->eip != 0x40f817u) return;
    }
    c->eip = 0x40f812u; recomp_jump(c, 0x40f817u); return;
}
void fn_0040f817(X86 *RECOMP_CTX c) {
    {   /* 0040f817 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040f818 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0x1cu), (uint32_t)(c->r[0]));  /* 0040f819 MOV dword ptr [EBP + 0x1c],EAX */
    c->r[0] = rd32(0x417548u);  /* 0040f81c MOV EAX,dword ptr [0x417548] */
    {   /* 0040f821 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x40f824u; recomp_jump(c, 0x40f841u); return; }  /* 0040f824 JNE 0x40f841 */
    c->eip = 0x40f824u; recomp_jump(c, 0x40f826u); return;
}
void fn_0040f81c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417548u);  /* 0040f81c MOV EAX,dword ptr [0x417548] */
    {   /* 0040f821 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x40f824u; recomp_jump(c, 0x40f841u); return; }  /* 0040f824 JNE 0x40f841 */
    c->eip = 0x40f824u; recomp_jump(c, 0x40f826u); return;
}
void fn_0040f826(X86 *RECOMP_CTX c) {
    {   /* 0040f826 PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f829 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f82c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f82d PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f830 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f833 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f836 CALL dword ptr [0x4110b4] */
        uint32_t t_ = rd32(0x4110b4u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f83cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f83cu) return;
    }
    c->eip = 0x40f836u; recomp_jump(c, 0x40f83cu); return;
}
void fn_0040f83c(X86 *RECOMP_CTX c) {
    c->eip = 0x40f83cu; recomp_jump(c, 0x40f9e8u); return;  /* 0040f83c JMP 0x40f9e8 */
}
void fn_0040f841(X86 *RECOMP_CTX c) {
    {   /* 0040f841 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f843u; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f843 JNE 0x40f9e6 */
    c->eip = 0x40f843u; recomp_jump(c, 0x40f849u); return;
}
void fn_0040f849(X86 *RECOMP_CTX c) {
    {   /* 0040f849 CMP dword ptr [EBP + 0x20],EBX */
        uint32_t ad_ = (c->r[5] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x40f84cu; recomp_jump(c, 0x40f856u); return; }  /* 0040f84c JNE 0x40f856 */
    c->eip = 0x40f84cu; recomp_jump(c, 0x40f84eu); return;
}
void fn_0040f84e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x4172b4u);  /* 0040f84e MOV EAX,dword ptr [0x4172b4] */
    wr32((c->r[5] + 0x20u), (uint32_t)(c->r[0]));  /* 0040f853 MOV dword ptr [EBP + 0x20],EAX */
    {   /* 0040f856 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f858u; recomp_jump(c, 0x40f863u); return; }  /* 0040f858 JE 0x40f863 */
    c->eip = 0x40f858u; recomp_jump(c, 0x40f85au); return;
}
void fn_0040f856(X86 *RECOMP_CTX c) {
    {   /* 0040f856 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f858u; recomp_jump(c, 0x40f863u); return; }  /* 0040f858 JE 0x40f863 */
    c->eip = 0x40f858u; recomp_jump(c, 0x40f85au); return;
}
void fn_0040f85a(X86 *RECOMP_CTX c) {
    {   /* 0040f85a CMP dword ptr [EBP + 0x1c],EBX */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if (!c->eflags_zf) { c->eip = 0x40f85du; recomp_jump(c, 0x40f8fbu); return; }  /* 0040f85d JNE 0x40f8fb */
    c->eip = 0x40f85du; recomp_jump(c, 0x40f863u); return;
}
void fn_0040f863(X86 *RECOMP_CTX c) {
    {   /* 0040f863 CMP ESI,dword ptr [EBP + 0x1c] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40f866u; recomp_jump(c, 0x40f870u); return; }  /* 0040f866 JNE 0x40f870 */
    c->eip = 0x40f866u; recomp_jump(c, 0x40f868u); return;
}
void fn_0040f868(X86 *RECOMP_CTX c) {
    {   /* 0040f868 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f86a POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40f86bu; recomp_jump(c, 0x40f9e8u); return;  /* 0040f86b JMP 0x40f9e8 */
}
void fn_0040f86a(X86 *RECOMP_CTX c) {
    {   /* 0040f86a POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x40f86bu; recomp_jump(c, 0x40f9e8u); return;  /* 0040f86b JMP 0x40f9e8 */
}
void fn_0040f870(X86 *RECOMP_CTX c) {
    {   /* 0040f870 CMP dword ptr [EBP + 0x1c],EDI */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f873u; recomp_jump(c, 0x40f87cu); return; }  /* 0040f873 JLE 0x40f87c */
    c->eip = 0x40f873u; recomp_jump(c, 0x40f875u); return;
}
void fn_0040f875(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0040f875 MOV EAX,EDI */
    c->eip = 0x40f877u; recomp_jump(c, 0x40f9e8u); return;  /* 0040f877 JMP 0x40f9e8 */
}
void fn_0040f87c(X86 *RECOMP_CTX c) {
    {   /* 0040f87c CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x40f87eu; recomp_jump(c, 0x40f8c1u); return; }  /* 0040f87e JG 0x40f8c1 */
    c->eip = 0x40f87eu; recomp_jump(c, 0x40f880u); return;
}
void fn_0040f880(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffc4u);  /* 0040f880 LEA EAX,dword ptr [EBP + -0x3c] */
    {   /* 0040f883 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f884 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f887 CALL dword ptr [0x4110fc] */
        uint32_t t_ = rd32(0x4110fcu);
        c->r[4] -= 4; wr32(c->r[4], 0x40f88du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f88du) return;
    }
    c->eip = 0x40f887u; recomp_jump(c, 0x40f88du); return;
}
void fn_0040f88d(X86 *RECOMP_CTX c) {
    {   /* 0040f88d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f88fu; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f88f JE 0x40f9e6 */
    c->eip = 0x40f88fu; recomp_jump(c, 0x40f895u); return;
}
void fn_0040f895(X86 *RECOMP_CTX c) {
    {   /* 0040f895 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f897u; recomp_jump(c, 0x40f8c5u); return; }  /* 0040f897 JLE 0x40f8c5 */
    c->eip = 0x40f897u; recomp_jump(c, 0x40f899u); return;
}
void fn_0040f899(X86 *RECOMP_CTX c) {
    {   /* 0040f899 CMP dword ptr [EBP + -0x3c],0x2 */
        uint32_t ad_ = (c->r[5] + 0xffffffc4u);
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
    if (c->eflags_cf) { c->eip = 0x40f89du; recomp_jump(c, 0x40f8c1u); return; }  /* 0040f89d JB 0x40f8c1 */
    c->eip = 0x40f89du; recomp_jump(c, 0x40f89fu); return;
}
void fn_0040f89f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffcau);  /* 0040f89f LEA EAX,dword ptr [EBP + -0x36] */
    {   /* 0040f8a2 CMP byte ptr [EBP + -0x36],BL */
        uint32_t ad_ = (c->r[5] + 0xffffffcau);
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
    if (c->eflags_zf) { c->eip = 0x40f8a5u; recomp_jump(c, 0x40f8c1u); return; }  /* 0040f8a5 JE 0x40f8c1 */
    c->eip = 0x40f8a5u; recomp_jump(c, 0x40f8a7u); return;
}
void fn_0040f8a7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0040f8a7 MOV DL,byte ptr [EAX + 0x1] */
    {   /* 0040f8aa CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f8acu; recomp_jump(c, 0x40f8c1u); return; }  /* 0040f8ac JE 0x40f8c1 */
    c->eip = 0x40f8acu; recomp_jump(c, 0x40f8aeu); return;
}
void fn_0040f8ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0040f8ae MOV ECX,dword ptr [EBP + 0x10] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0040f8b1 MOV CL,byte ptr [ECX] */
    {   /* 0040f8b3 CMP CL,byte ptr [EAX] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40f8b5u; recomp_jump(c, 0x40f8bbu); return; }  /* 0040f8b5 JB 0x40f8bb */
    c->eip = 0x40f8b5u; recomp_jump(c, 0x40f8b7u); return;
}
void fn_0040f8b7(X86 *RECOMP_CTX c) {
    {   /* 0040f8b7 CMP CL,DL */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f8b9u; recomp_jump(c, 0x40f868u); return; }  /* 0040f8b9 JBE 0x40f868 */
    c->eip = 0x40f8b9u; recomp_jump(c, 0x40f8bbu); return;
}
void fn_0040f8bb(X86 *RECOMP_CTX c) {
    {   /* 0040f8bb INC EAX */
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
    {   /* 0040f8bc INC EAX */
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
    {   /* 0040f8bd CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x40f8bfu; recomp_jump(c, 0x40f8a7u); return; }  /* 0040f8bf JNE 0x40f8a7 */
    c->eip = 0x40f8bfu; recomp_jump(c, 0x40f8c1u); return;
}
void fn_0040f8c1(X86 *RECOMP_CTX c) {
    {   /* 0040f8c1 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x40f8c3u; recomp_jump(c, 0x40f86au); return;  /* 0040f8c3 JMP 0x40f86a */
}
void fn_0040f8c5(X86 *RECOMP_CTX c) {
    {   /* 0040f8c5 CMP dword ptr [EBP + 0x1c],EBX */
        uint32_t ad_ = (c->r[5] + 0x1cu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x40f8c8u; recomp_jump(c, 0x40f8fbu); return; }  /* 0040f8c8 JLE 0x40f8fb */
    c->eip = 0x40f8c8u; recomp_jump(c, 0x40f8cau); return;
}
void fn_0040f8ca(X86 *RECOMP_CTX c) {
    {   /* 0040f8ca CMP dword ptr [EBP + -0x3c],0x2 */
        uint32_t ad_ = (c->r[5] + 0xffffffc4u);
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
    if (c->eflags_cf) { c->eip = 0x40f8ceu; recomp_jump(c, 0x40f875u); return; }  /* 0040f8ce JB 0x40f875 */
    c->eip = 0x40f8ceu; recomp_jump(c, 0x40f8d0u); return;
}
void fn_0040f8d0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffcau);  /* 0040f8d0 LEA EAX,dword ptr [EBP + -0x36] */
    {   /* 0040f8d3 CMP byte ptr [EBP + -0x36],BL */
        uint32_t ad_ = (c->r[5] + 0xffffffcau);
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
    if (c->eflags_zf) { c->eip = 0x40f8d6u; recomp_jump(c, 0x40f875u); return; }  /* 0040f8d6 JE 0x40f875 */
    c->eip = 0x40f8d6u; recomp_jump(c, 0x40f8d8u); return;
}
void fn_0040f8d8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0040f8d8 MOV DL,byte ptr [EAX + 0x1] */
    {   /* 0040f8db CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f8ddu; recomp_jump(c, 0x40f875u); return; }  /* 0040f8dd JE 0x40f875 */
    c->eip = 0x40f8ddu; recomp_jump(c, 0x40f8dfu); return;
}
void fn_0040f8df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 0040f8df MOV ECX,dword ptr [EBP + 0x18] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0040f8e2 MOV CL,byte ptr [ECX] */
    {   /* 0040f8e4 CMP CL,byte ptr [EAX] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x40f8e6u; recomp_jump(c, 0x40f8f0u); return; }  /* 0040f8e6 JB 0x40f8f0 */
    c->eip = 0x40f8e6u; recomp_jump(c, 0x40f8e8u); return;
}
void fn_0040f8e8(X86 *RECOMP_CTX c) {
    {   /* 0040f8e8 CMP CL,DL */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x40f8eau; recomp_jump(c, 0x40f868u); return; }  /* 0040f8ea JBE 0x40f868 */
    c->eip = 0x40f8eau; recomp_jump(c, 0x40f8f0u); return;
}
void fn_0040f8f0(X86 *RECOMP_CTX c) {
    {   /* 0040f8f0 INC EAX */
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
    {   /* 0040f8f1 INC EAX */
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
    {   /* 0040f8f2 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x40f8f4u; recomp_jump(c, 0x40f8d8u); return; }  /* 0040f8f4 JNE 0x40f8d8 */
    c->eip = 0x40f8f4u; recomp_jump(c, 0x40f8f6u); return;
}
void fn_0040f8f6(X86 *RECOMP_CTX c) {
    c->eip = 0x40f8f6u; recomp_jump(c, 0x40f875u); return;  /* 0040f8f6 JMP 0x40f875 */
}
void fn_0040f8fb(X86 *RECOMP_CTX c) {
    {   /* 0040f8fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8fc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8fd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f8fe PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f901 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f903 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f906 CALL dword ptr [0x411120] */
        uint32_t t_ = rd32(0x411120u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f90cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f90cu) return;
    }
    c->eip = 0x40f906u; recomp_jump(c, 0x40f90cu); return;
}
void fn_0040f90c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0040f90c MOV dword ptr [EBP + -0x1c],EAX */
    {   /* 0040f90f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x40f911u; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f911 JE 0x40f9e6 */
    c->eip = 0x40f911u; recomp_jump(c, 0x40f917u); return;
}
void fn_0040f917(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0040f917 MOV dword ptr [EBP + -0x4],EBX */
    {   /* 0040f91a ADD EAX,EAX */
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
    {   /* 0040f91c ADD EAX,0x3 */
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
    {   /* 0040f91f AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f921 CALL 0x407850 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f926u);
        recomp_call(c, 0x407850u);
        if (c->eip != 0x40f926u) return;
    }
    c->eip = 0x40f921u; recomp_jump(c, 0x40f926u); return;
}
void fn_0040f926(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 0040f926 MOV dword ptr [EBP + -0x18],ESP */
    c->r[0] = c->r[4];  /* 0040f929 MOV EAX,ESP */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 0040f92b MOV dword ptr [EBP + -0x24],EAX */
    {   /* 0040f92e OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f932u; recomp_jump(c, 0x40f94au); return;  /* 0040f932 JMP 0x40f94a */
}
void fn_0040f94a(X86 *RECOMP_CTX c) {
    {   /* 0040f94a CMP dword ptr [EBP + -0x24],EBX */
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
    if (c->eflags_zf) { c->eip = 0x40f94du; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f94d JE 0x40f9e6 */
    c->eip = 0x40f94du; recomp_jump(c, 0x40f953u); return;
}
void fn_0040f953(X86 *RECOMP_CTX c) {
    {   /* 0040f953 PUSH dword ptr [EBP + -0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffe4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f956 PUSH dword ptr [EBP + -0x24] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffdcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f959 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f95a PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f95d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f95e PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x411120u);  /* 0040f961 MOV ESI,dword ptr [0x411120] */
    {   /* 0040f967 CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40f969u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f969u) return;
    }
    c->eip = 0x40f967u; recomp_jump(c, 0x40f969u); return;
}
void fn_0040f969(X86 *RECOMP_CTX c) {
    {   /* 0040f969 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f96bu; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f96b JE 0x40f9e6 */
    c->eip = 0x40f96bu; recomp_jump(c, 0x40f96du); return;
}
void fn_0040f96d(X86 *RECOMP_CTX c) {
    {   /* 0040f96d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f96e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f96f PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f972 PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f975 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f977 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f97a CALL ESI */
        uint32_t t_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], 0x40f97cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f97cu) return;
    }
    c->eip = 0x40f97au; recomp_jump(c, 0x40f97cu); return;
}
void fn_0040f97c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040f97c MOV ESI,EAX */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[6]));  /* 0040f97e MOV dword ptr [EBP + -0x20],ESI */
    {   /* 0040f981 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f983u; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f983 JE 0x40f9e6 */
    c->eip = 0x40f983u; recomp_jump(c, 0x40f985u); return;
}
void fn_0040f985(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 0040f985 MOV dword ptr [EBP + -0x4],EDI */
    c->r[0] = (c->r[6] + c->r[6]);  /* 0040f988 LEA EAX,dword ptr [ESI + ESI*0x1] */
    {   /* 0040f98b ADD EAX,0x3 */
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
    {   /* 0040f98e AND AL,0xfc */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfcu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040f990 CALL 0x407850 */
        c->r[4] -= 4; wr32(c->r[4], 0x40f995u);
        recomp_call(c, 0x407850u);
        if (c->eip != 0x40f995u) return;
    }
    c->eip = 0x40f990u; recomp_jump(c, 0x40f995u); return;
}
void fn_0040f995(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 0040f995 MOV dword ptr [EBP + -0x18],ESP */
    c->r[7] = c->r[4];  /* 0040f998 MOV EDI,ESP */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[7]));  /* 0040f99a MOV dword ptr [EBP + -0x28],EDI */
    {   /* 0040f99d OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40f9a1u; recomp_jump(c, 0x40f9b5u); return;  /* 0040f9a1 JMP 0x40f9b5 */
}
void fn_0040f9b5(X86 *RECOMP_CTX c) {
    {   /* 0040f9b5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x40f9b7u; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f9b7 JE 0x40f9e6 */
    c->eip = 0x40f9b7u; recomp_jump(c, 0x40f9b9u); return;
}
void fn_0040f9b9(X86 *RECOMP_CTX c) {
    {   /* 0040f9b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9ba PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9bb PUSH dword ptr [EBP + 0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9be PUSH dword ptr [EBP + 0x18] */
        uint32_t v_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9c1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9c3 PUSH dword ptr [EBP + 0x20] */
        uint32_t v_ = rd32((c->r[5] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9c6 CALL dword ptr [0x411120] */
        uint32_t t_ = rd32(0x411120u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f9ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f9ccu) return;
    }
    c->eip = 0x40f9c6u; recomp_jump(c, 0x40f9ccu); return;
}
void fn_0040f9cc(X86 *RECOMP_CTX c) {
    {   /* 0040f9cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40f9ceu; recomp_jump(c, 0x40f9e6u); return; }  /* 0040f9ce JE 0x40f9e6 */
    c->eip = 0x40f9ceu; recomp_jump(c, 0x40f9d0u); return;
}
void fn_0040f9d0(X86 *RECOMP_CTX c) {
    {   /* 0040f9d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9d2 PUSH dword ptr [EBP + -0x1c] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffe4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9d5 PUSH dword ptr [EBP + -0x24] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffdcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9d8 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9db PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040f9de CALL dword ptr [0x4110b0] */
        uint32_t t_ = rd32(0x4110b0u);
        c->r[4] -= 4; wr32(c->r[4], 0x40f9e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40f9e4u) return;
    }
    c->eip = 0x40f9deu; recomp_jump(c, 0x40f9e4u); return;
}
void fn_0040f9e4(X86 *RECOMP_CTX c) {
    c->eip = 0x40f9e4u; recomp_jump(c, 0x40f9e8u); return;  /* 0040f9e4 JMP 0x40f9e8 */
}
void fn_0040f9e6(X86 *RECOMP_CTX c) {
    {   /* 0040f9e6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffb4u);  /* 0040f9e8 LEA ESP,dword ptr [EBP + -0x4c] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 0040f9eb MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0040f9ee MOV dword ptr FS:[0x0],ECX */
    {   /* 0040f9f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f9f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f9f7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f9f8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f9f9 RET */
}
void fn_0040f9e8(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[5] + 0xffffffb4u);  /* 0040f9e8 LEA ESP,dword ptr [EBP + -0x4c] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 0040f9eb MOV ECX,dword ptr [EBP + -0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0040f9ee MOV dword ptr FS:[0x0],ECX */
    {   /* 0040f9f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040f9f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040f9f7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040f9f8 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040f9f9 RET */
}
void fn_0040f9fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0040f9fa MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0040f9fe MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0040fa02 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fa04 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[2] + 0xffffffffu);  /* 0040fa05 LEA ECX,dword ptr [EDX + -0x1] */
    if (c->eflags_zf) { c->eip = 0x40fa08u; recomp_jump(c, 0x40fa17u); return; }  /* 0040fa08 JE 0x40fa17 */
    c->eip = 0x40fa08u; recomp_jump(c, 0x40fa0au); return;
}
void fn_0040fa0a(X86 *RECOMP_CTX c) {
    {   /* 0040fa0a CMP byte ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40fa0du; recomp_jump(c, 0x40fa17u); return; }  /* 0040fa0d JE 0x40fa17 */
    c->eip = 0x40fa0du; recomp_jump(c, 0x40fa0fu); return;
}
void fn_0040fa0f(X86 *RECOMP_CTX c) {
    {   /* 0040fa0f INC EAX */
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
    c->r[6] = c->r[1];  /* 0040fa10 MOV ESI,ECX */
    {   /* 0040fa12 DEC ECX */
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
    {   /* 0040fa13 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fa15u; recomp_jump(c, 0x40fa0au); return; }  /* 0040fa15 JNE 0x40fa0a */
    c->eip = 0x40fa15u; recomp_jump(c, 0x40fa17u); return;
}
void fn_0040fa17(X86 *RECOMP_CTX c) {
    {   /* 0040fa17 CMP byte ptr [EAX],0x0 */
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
    {   /* 0040fa1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x40fa1bu; recomp_jump(c, 0x40fa22u); return; }  /* 0040fa1b JNE 0x40fa22 */
    c->eip = 0x40fa1bu; recomp_jump(c, 0x40fa1du); return;
}
void fn_0040fa1d(X86 *RECOMP_CTX c) {
    {   /* 0040fa1d SUB EAX,dword ptr [ESP + 0x4] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x4u));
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fa21 RET */
}
void fn_0040fa22(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0040fa22 MOV EAX,EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fa24 RET */
}
void fn_0040fa25(X86 *RECOMP_CTX c) {
    {   /* 0040fa25 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040fa26 MOV EBP,ESP */
    {   /* 0040fa28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa29 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa2a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa2b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa2c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa2d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fa2f CMP dword ptr [EBP + 0x8],EDI */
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
    if (c->eflags_zf) { c->eip = 0x40fa32u; recomp_jump(c, 0x40fa89u); return; }  /* 0040fa32 JE 0x40fa89 */
    c->eip = 0x40fa32u; recomp_jump(c, 0x40fa34u); return;
}
void fn_0040fa34(X86 *RECOMP_CTX c) {
    {   /* 0040fa34 PUSH 0x3d */
        uint32_t v_ = 0x3du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa36 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa39 CALL 0x40fc6b */
        c->r[4] -= 4; wr32(c->r[4], 0x40fa3eu);
        recomp_call(c, 0x40fc6bu);
        if (c->eip != 0x40fa3eu) return;
    }
    c->eip = 0x40fa39u; recomp_jump(c, 0x40fa3eu); return;
}
void fn_0040fa3e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040fa3e MOV ESI,EAX */
    {   /* 0040fa40 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fa41 CMP ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fa43 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[6]));  /* 0040fa44 MOV dword ptr [EBP + -0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x40fa47u; recomp_jump(c, 0x40fa89u); return; }  /* 0040fa47 JE 0x40fa89 */
    c->eip = 0x40fa47u; recomp_jump(c, 0x40fa49u); return;
}
void fn_0040fa49(X86 *RECOMP_CTX c) {
    {   /* 0040fa49 CMP dword ptr [EBP + 0x8],ESI */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x40fa4cu; recomp_jump(c, 0x40fa89u); return; }  /* 0040fa4c JE 0x40fa89 */
    c->eip = 0x40fa4cu; recomp_jump(c, 0x40fa4eu); return;
}
void fn_0040fa4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0x417228u);  /* 0040fa4e MOV EAX,dword ptr [0x417228] */
    {   /* 0040fa53 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fa55 CMP byte ptr [ESI + 0x1],BL */
        uint32_t ad_ = (c->r[6] + 0x1u);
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
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0040fa58 SETE BL */
    {   /* 0040fa5b CMP EAX,dword ptr [0x41722c] */
        uint32_t a_ = c->r[0], b_ = rd32(0x41722cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fa61u; recomp_jump(c, 0x40fa6fu); return; }  /* 0040fa61 JNE 0x40fa6f */
    c->eip = 0x40fa61u; recomp_jump(c, 0x40fa63u); return;
}
void fn_0040fa63(X86 *RECOMP_CTX c) {
    {   /* 0040fa63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa64 CALL 0x40fc04 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fa69u);
        recomp_call(c, 0x40fc04u);
        if (c->eip != 0x40fa69u) return;
    }
    c->eip = 0x40fa64u; recomp_jump(c, 0x40fa69u); return;
}
void fn_0040fa69(X86 *RECOMP_CTX c) {
    {   /* 0040fa69 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(0x417228u, (uint32_t)(c->r[0]));  /* 0040fa6a MOV dword ptr [0x417228],EAX */
    {   /* 0040fa6f CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fa71u; recomp_jump(c, 0x40fac7u); return; }  /* 0040fa71 JNE 0x40fac7 */
    c->eip = 0x40fa71u; recomp_jump(c, 0x40fa73u); return;
}
void fn_0040fa6f(X86 *RECOMP_CTX c) {
    {   /* 0040fa6f CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fa71u; recomp_jump(c, 0x40fac7u); return; }  /* 0040fa71 JNE 0x40fac7 */
    c->eip = 0x40fa71u; recomp_jump(c, 0x40fa73u); return;
}
void fn_0040fa73(X86 *RECOMP_CTX c) {
    {   /* 0040fa73 CMP dword ptr [EBP + 0xc],EDI */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x40fa76u; recomp_jump(c, 0x40fa91u); return; }  /* 0040fa76 JE 0x40fa91 */
    c->eip = 0x40fa76u; recomp_jump(c, 0x40fa78u); return;
}
void fn_0040fa78(X86 *RECOMP_CTX c) {
    {   /* 0040fa78 CMP dword ptr [0x417230],EDI */
        uint32_t ad_ = 0x417230u;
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
    if (c->eflags_zf) { c->eip = 0x40fa7eu; recomp_jump(c, 0x40fa91u); return; }  /* 0040fa7e JE 0x40fa91 */
    c->eip = 0x40fa7eu; recomp_jump(c, 0x40fa80u); return;
}
void fn_0040fa80(X86 *RECOMP_CTX c) {
    {   /* 0040fa80 CALL 0x40f70f */
        c->r[4] -= 4; wr32(c->r[4], 0x40fa85u);
        recomp_call(c, 0x40f70fu);
        if (c->eip != 0x40fa85u) return;
    }
    c->eip = 0x40fa80u; recomp_jump(c, 0x40fa85u); return;
}
void fn_0040fa85(X86 *RECOMP_CTX c) {
    {   /* 0040fa85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fa87u; recomp_jump(c, 0x40fac7u); return; }  /* 0040fa87 JE 0x40fac7 */
    c->eip = 0x40fa87u; recomp_jump(c, 0x40fa89u); return;
}
void fn_0040fa89(X86 *RECOMP_CTX c) {
    {   /* 0040fa89 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fa8c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fa8d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040fa8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040fa8f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fa90 RET */
}
void fn_0040fa8c(X86 *RECOMP_CTX c) {
    {   /* 0040fa8c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fa8d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040fa8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0040fa8f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fa90 RET */
}
void fn_0040fa91(X86 *RECOMP_CTX c) {
    {   /* 0040fa91 CMP EBX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x40fa93u; recomp_jump(c, 0x40fba5u); return; }  /* 0040fa93 JNE 0x40fba5 */
    c->eip = 0x40fa93u; recomp_jump(c, 0x40fa99u); return;
}
void fn_0040fa99(X86 *RECOMP_CTX c) {
    {   /* 0040fa99 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fa9b CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40faa0u);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40faa0u) return;
    }
    c->eip = 0x40fa9bu; recomp_jump(c, 0x40faa0u); return;
}
void fn_0040faa0(X86 *RECOMP_CTX c) {
    {   /* 0040faa0 CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040faa2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(0x417228u, (uint32_t)(c->r[0]));  /* 0040faa3 MOV dword ptr [0x417228],EAX */
    if (c->eflags_zf) { c->eip = 0x40faa8u; recomp_jump(c, 0x40fa89u); return; }  /* 0040faa8 JE 0x40fa89 */
    c->eip = 0x40faa8u; recomp_jump(c, 0x40faaau); return;
}
void fn_0040faaa(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0040faaa MOV dword ptr [EAX],EDI */
    {   /* 0040faac CMP dword ptr [0x417230],EDI */
        uint32_t ad_ = 0x417230u;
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
    if (!c->eflags_zf) { c->eip = 0x40fab2u; recomp_jump(c, 0x40fac7u); return; }  /* 0040fab2 JNE 0x40fac7 */
    c->eip = 0x40fab2u; recomp_jump(c, 0x40fab4u); return;
}
void fn_0040fab4(X86 *RECOMP_CTX c) {
    {   /* 0040fab4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fab6 CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fabbu);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40fabbu) return;
    }
    c->eip = 0x40fab6u; recomp_jump(c, 0x40fabbu); return;
}
void fn_0040fabb(X86 *RECOMP_CTX c) {
    {   /* 0040fabb CMP EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fabd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(0x417230u, (uint32_t)(c->r[0]));  /* 0040fabe MOV dword ptr [0x417230],EAX */
    if (c->eflags_zf) { c->eip = 0x40fac3u; recomp_jump(c, 0x40fa89u); return; }  /* 0040fac3 JE 0x40fa89 */
    c->eip = 0x40fac3u; recomp_jump(c, 0x40fac5u); return;
}
void fn_0040fac5(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0040fac5 MOV dword ptr [EAX],EDI */
    {   /* 0040fac7 SUB ESI,dword ptr [EBP + 0x8] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x8u));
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
    c->r[7] = rd32(0x417228u);  /* 0040faca MOV EDI,dword ptr [0x417228] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 0040fad0 MOV dword ptr [EBP + -0x4],EDI */
    {   /* 0040fad3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fad4 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fad7 CALL 0x40fbac */
        c->r[4] -= 4; wr32(c->r[4], 0x40fadcu);
        recomp_call(c, 0x40fbacu);
        if (c->eip != 0x40fadcu) return;
    }
    c->eip = 0x40fad7u; recomp_jump(c, 0x40fadcu); return;
}
void fn_0040fac7(X86 *RECOMP_CTX c) {
    {   /* 0040fac7 SUB ESI,dword ptr [EBP + 0x8] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x8u));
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
    c->r[7] = rd32(0x417228u);  /* 0040faca MOV EDI,dword ptr [0x417228] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 0040fad0 MOV dword ptr [EBP + -0x4],EDI */
    {   /* 0040fad3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fad4 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fad7 CALL 0x40fbac */
        c->r[4] -= 4; wr32(c->r[4], 0x40fadcu);
        recomp_call(c, 0x40fbacu);
        if (c->eip != 0x40fadcu) return;
    }
    c->eip = 0x40fad7u; recomp_jump(c, 0x40fadcu); return;
}
void fn_0040fadc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040fadc MOV ESI,EAX */
    {   /* 0040fade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fadf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fae1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x40fae2u; recomp_jump(c, 0x40fb27u); return; }  /* 0040fae2 JL 0x40fb27 */
    c->eip = 0x40fae2u; recomp_jump(c, 0x40fae4u); return;
}
void fn_0040fae4(X86 *RECOMP_CTX c) {
    {   /* 0040fae4 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x40fae7u; recomp_jump(c, 0x40fb27u); return; }  /* 0040fae7 JE 0x40fb27 */
    c->eip = 0x40fae7u; recomp_jump(c, 0x40fae9u); return;
}
void fn_0040fae9(X86 *RECOMP_CTX c) {
    {   /* 0040fae9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40faebu; recomp_jump(c, 0x40fb1fu); return; }  /* 0040faeb JE 0x40fb1f */
    c->eip = 0x40faebu; recomp_jump(c, 0x40faedu); return;
}
void fn_0040faed(X86 *RECOMP_CTX c) {
    {   /* 0040faed PUSH dword ptr [EDI + ESI*0x4] */
        uint32_t v_ = rd32((c->r[7] + c->r[6] * 4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[7] + c->r[6] * 4u);  /* 0040faf0 LEA EDI,dword ptr [EDI + ESI*0x4] */
    {   /* 0040faf3 CALL 0x4077de */
        c->r[4] -= 4; wr32(c->r[4], 0x40faf8u);
        recomp_call(c, 0x4077deu);
        if (c->eip != 0x40faf8u) return;
    }
    c->eip = 0x40faf3u; recomp_jump(c, 0x40faf8u); return;
}
void fn_0040faf8(X86 *RECOMP_CTX c) {
    {   /* 0040faf8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040faf9 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x40fafcu; recomp_jump(c, 0x40fb09u); return; }  /* 0040fafc JE 0x40fb09 */
    c->eip = 0x40fafcu; recomp_jump(c, 0x40fafeu); return;
}
void fn_0040faf9(X86 *RECOMP_CTX c) {
    {   /* 0040faf9 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x40fafcu; recomp_jump(c, 0x40fb09u); return; }  /* 0040fafc JE 0x40fb09 */
    c->eip = 0x40fafcu; recomp_jump(c, 0x40fafeu); return;
}
void fn_0040fafe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0040fafe MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0040fb01 INC ESI */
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
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0040fb02 MOV dword ptr [EDI],EAX */
    {   /* 0040fb04 ADD EDI,0x4 */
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
    c->eip = 0x40fb07u; recomp_jump(c, 0x40faf9u); return;  /* 0040fb07 JMP 0x40faf9 */
}
void fn_0040fb09(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040fb09 MOV EAX,ESI */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0040fb0b SHL EAX,0x2 */
    {   /* 0040fb0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb0f PUSH dword ptr [EBP + -0x4] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffffcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb12 CALL 0x408ec4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb17u);
        recomp_call(c, 0x408ec4u);
        if (c->eip != 0x40fb17u) return;
    }
    c->eip = 0x40fb12u; recomp_jump(c, 0x40fb17u); return;
}
void fn_0040fb17(X86 *RECOMP_CTX c) {
    {   /* 0040fb17 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fb18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb1a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40fb1bu; recomp_jump(c, 0x40fb59u); return; }  /* 0040fb1b JE 0x40fb59 */
    c->eip = 0x40fb1bu; recomp_jump(c, 0x40fb1du); return;
}
void fn_0040fb1d(X86 *RECOMP_CTX c) {
    c->eip = 0x40fb1du; recomp_jump(c, 0x40fb54u); return;  /* 0040fb1d JMP 0x40fb54 */
}
void fn_0040fb1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0040fb1f MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[7] + c->r[6] * 4u), (uint32_t)(c->r[0]));  /* 0040fb22 MOV dword ptr [EDI + ESI*0x4],EAX */
    c->eip = 0x40fb25u; recomp_jump(c, 0x40fb59u); return;  /* 0040fb25 JMP 0x40fb59 */
}
void fn_0040fb27(X86 *RECOMP_CTX c) {
    {   /* 0040fb27 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fb29u; recomp_jump(c, 0x40fba5u); return; }  /* 0040fb29 JNE 0x40fba5 */
    c->eip = 0x40fb29u; recomp_jump(c, 0x40fb2bu); return;
}
void fn_0040fb2b(X86 *RECOMP_CTX c) {
    {   /* 0040fb2b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x40fb2du; recomp_jump(c, 0x40fb31u); return; }  /* 0040fb2d JGE 0x40fb31 */
    c->eip = 0x40fb2du; recomp_jump(c, 0x40fb2fu); return;
}
void fn_0040fb2f(X86 *RECOMP_CTX c) {
    {   /* 0040fb2f NEG ESI */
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
    c->r[0] = (c->r[6] * 4u + 0x8u);  /* 0040fb31 LEA EAX,dword ptr [ESI*0x4 + 0x8] */
    {   /* 0040fb38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb3a CALL 0x408ec4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb3fu);
        recomp_call(c, 0x408ec4u);
        if (c->eip != 0x40fb3fu) return;
    }
    c->eip = 0x40fb3au; recomp_jump(c, 0x40fb3fu); return;
}
void fn_0040fb31(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] * 4u + 0x8u);  /* 0040fb31 LEA EAX,dword ptr [ESI*0x4 + 0x8] */
    {   /* 0040fb38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb3a CALL 0x408ec4 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb3fu);
        recomp_call(c, 0x408ec4u);
        if (c->eip != 0x40fb3fu) return;
    }
    c->eip = 0x40fb3au; recomp_jump(c, 0x40fb3fu); return;
}
void fn_0040fb3f(X86 *RECOMP_CTX c) {
    {   /* 0040fb3f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fb40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb42 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40fb43u; recomp_jump(c, 0x40fa89u); return; }  /* 0040fb43 JE 0x40fa89 */
    c->eip = 0x40fb43u; recomp_jump(c, 0x40fb49u); return;
}
void fn_0040fb49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040fb49 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[0] + c->r[6] * 4u), (uint32_t)(c->r[1]));  /* 0040fb4c MOV dword ptr [EAX + ESI*0x4],ECX */
    {   /* 0040fb4f AND dword ptr [EAX + ESI*0x4 + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[6] * 4u + 0x4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0x417228u, (uint32_t)(c->r[0]));  /* 0040fb54 MOV dword ptr [0x417228],EAX */
    {   /* 0040fb59 CMP dword ptr [EBP + 0xc],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40fb5du; recomp_jump(c, 0x40fba5u); return; }  /* 0040fb5d JE 0x40fba5 */
    c->eip = 0x40fb5du; recomp_jump(c, 0x40fb5fu); return;
}
void fn_0040fb54(X86 *RECOMP_CTX c) {
    wr32(0x417228u, (uint32_t)(c->r[0]));  /* 0040fb54 MOV dword ptr [0x417228],EAX */
    {   /* 0040fb59 CMP dword ptr [EBP + 0xc],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40fb5du; recomp_jump(c, 0x40fba5u); return; }  /* 0040fb5d JE 0x40fba5 */
    c->eip = 0x40fb5du; recomp_jump(c, 0x40fb5fu); return;
}
void fn_0040fb59(X86 *RECOMP_CTX c) {
    {   /* 0040fb59 CMP dword ptr [EBP + 0xc],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x40fb5du; recomp_jump(c, 0x40fba5u); return; }  /* 0040fb5d JE 0x40fba5 */
    c->eip = 0x40fb5du; recomp_jump(c, 0x40fb5fu); return;
}
void fn_0040fb5f(X86 *RECOMP_CTX c) {
    {   /* 0040fb5f PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb62 CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb67u);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40fb67u) return;
    }
    c->eip = 0x40fb62u; recomp_jump(c, 0x40fb67u); return;
}
void fn_0040fb67(X86 *RECOMP_CTX c) {
    {   /* 0040fb67 INC EAX */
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
    {   /* 0040fb68 INC EAX */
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
    {   /* 0040fb69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb6a CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb6fu);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40fb6fu) return;
    }
    c->eip = 0x40fb6au; recomp_jump(c, 0x40fb6fu); return;
}
void fn_0040fb6f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040fb6f MOV ESI,EAX */
    {   /* 0040fb71 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fb72 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb74 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40fb75u; recomp_jump(c, 0x40fba5u); return; }  /* 0040fb75 JE 0x40fba5 */
    c->eip = 0x40fb75u; recomp_jump(c, 0x40fb77u); return;
}
void fn_0040fb77(X86 *RECOMP_CTX c) {
    {   /* 0040fb77 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb7b CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fb80u);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40fb80u) return;
    }
    c->eip = 0x40fb7bu; recomp_jump(c, 0x40fb80u); return;
}
void fn_0040fb80(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040fb80 MOV EAX,ESI */
    {   /* 0040fb82 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fb83 SUB EAX,dword ptr [EBP + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0x8u));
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
    {   /* 0040fb86 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fb87 ADD EAX,dword ptr [EBP + -0x8] */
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
    {   /* 0040fb8a AND byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd8(ad_) & 0x0u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb8d INC EAX */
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
    {   /* 0040fb8e NEG EBX */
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
    {   /* 0040fb90 SBB EBX,EBX */
        uint32_t a_ = c->r[3], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = ~c->r[3];  /* 0040fb92 NOT EBX */
    {   /* 0040fb94 AND EBX,EAX */
        uint32_t r_ = (c->r[3] & c->r[0]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fb96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb97 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb98 CALL dword ptr [0x411150] */
        uint32_t t_ = rd32(0x411150u);
        c->r[4] -= 4; wr32(c->r[4], 0x40fb9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x40fb9eu) return;
    }
    c->eip = 0x40fb98u; recomp_jump(c, 0x40fb9eu); return;
}
void fn_0040fb9e(X86 *RECOMP_CTX c) {
    {   /* 0040fb9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fb9f CALL 0x4077de */
        c->r[4] -= 4; wr32(c->r[4], 0x40fba4u);
        recomp_call(c, 0x4077deu);
        if (c->eip != 0x40fba4u) return;
    }
    c->eip = 0x40fb9fu; recomp_jump(c, 0x40fba4u); return;
}
void fn_0040fba4(X86 *RECOMP_CTX c) {
    {   /* 0040fba4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fba5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40fba7u; recomp_jump(c, 0x40fa8cu); return;  /* 0040fba7 JMP 0x40fa8c */
}
void fn_0040fba5(X86 *RECOMP_CTX c) {
    {   /* 0040fba5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x40fba7u; recomp_jump(c, 0x40fa8cu); return;  /* 0040fba7 JMP 0x40fa8c */
}
void fn_0040fbac(X86 *RECOMP_CTX c) {
    {   /* 0040fbac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0x417228u);  /* 0040fbad MOV ESI,dword ptr [0x417228] */
    {   /* 0040fbb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0040fbb4 MOV EAX,dword ptr [ESI] */
    {   /* 0040fbb6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fbb8u; recomp_jump(c, 0x40fbe7u); return; }  /* 0040fbb8 JE 0x40fbe7 */
    c->eip = 0x40fbb8u; recomp_jump(c, 0x40fbbau); return;
}
void fn_0040fbba(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0040fbba MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0040fbbe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc0 PUSH dword ptr [ESP + 0x14] */
        uint32_t v_ = rd32((c->r[4] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc4 CALL 0x40f6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fbc9u);
        recomp_call(c, 0x40f6d0u);
        if (c->eip != 0x40fbc9u) return;
    }
    c->eip = 0x40fbc4u; recomp_jump(c, 0x40fbc9u); return;
}
void fn_0040fbbe(X86 *RECOMP_CTX c) {
    {   /* 0040fbbe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc0 PUSH dword ptr [ESP + 0x14] */
        uint32_t v_ = rd32((c->r[4] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fbc4 CALL 0x40f6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fbc9u);
        recomp_call(c, 0x40f6d0u);
        if (c->eip != 0x40fbc9u) return;
    }
    c->eip = 0x40fbc4u; recomp_jump(c, 0x40fbc9u); return;
}
void fn_0040fbc9(X86 *RECOMP_CTX c) {
    {   /* 0040fbc9 ADD ESP,0xc */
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
    {   /* 0040fbcc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fbceu; recomp_jump(c, 0x40fbddu); return; }  /* 0040fbce JNE 0x40fbdd */
    c->eip = 0x40fbceu; recomp_jump(c, 0x40fbd0u); return;
}
void fn_0040fbd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0040fbd0 MOV EAX,dword ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + c->r[7]))) & 0xffu);  /* 0040fbd2 MOV AL,byte ptr [EAX + EDI*0x1] */
    {   /* 0040fbd5 CMP AL,0x3d */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x3du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fbd7u; recomp_jump(c, 0x40fbf7u); return; }  /* 0040fbd7 JE 0x40fbf7 */
    c->eip = 0x40fbd7u; recomp_jump(c, 0x40fbd9u); return;
}
void fn_0040fbd9(X86 *RECOMP_CTX c) {
    {   /* 0040fbd9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fbdbu; recomp_jump(c, 0x40fbf7u); return; }  /* 0040fbdb JE 0x40fbf7 */
    c->eip = 0x40fbdbu; recomp_jump(c, 0x40fbddu); return;
}
void fn_0040fbdd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0040fbdd MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0040fbe0 ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 0040fbe3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fbe5u; recomp_jump(c, 0x40fbbeu); return; }  /* 0040fbe5 JNE 0x40fbbe */
    c->eip = 0x40fbe5u; recomp_jump(c, 0x40fbe7u); return;
}
void fn_0040fbe7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040fbe7 MOV EAX,ESI */
    {   /* 0040fbe9 SUB EAX,dword ptr [0x417228] */
        uint32_t a_ = c->r[0], b_ = rd32(0x417228u);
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0040fbef SAR EAX,0x2 */
    {   /* 0040fbf2 NEG EAX */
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
    {   /* 0040fbf4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fbf5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fbf6 RET */
}
void fn_0040fbf4(X86 *RECOMP_CTX c) {
    {   /* 0040fbf4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0040fbf5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fbf6 RET */
}
void fn_0040fbf7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0040fbf7 MOV EAX,ESI */
    {   /* 0040fbf9 SUB EAX,dword ptr [0x417228] */
        uint32_t a_ = c->r[0], b_ = rd32(0x417228u);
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0040fbff SAR EAX,0x2 */
    c->eip = 0x40fc02u; recomp_jump(c, 0x40fbf4u); return;  /* 0040fc02 JMP 0x40fbf4 */
}
void fn_0040fc04(X86 *RECOMP_CTX c) {
    {   /* 0040fc04 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0040fc05 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 0040fc09 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fc0b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x40fc0du; recomp_jump(c, 0x40fc13u); return; }  /* 0040fc0d JNE 0x40fc13 */
    c->eip = 0x40fc0du; recomp_jump(c, 0x40fc0fu); return;
}
void fn_0040fc0f(X86 *RECOMP_CTX c) {
    {   /* 0040fc0f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fc11 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fc12 RET */
}
void fn_0040fc13(X86 *RECOMP_CTX c) {
    {   /* 0040fc13 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    c->r[0] = (c->r[7] + 0x4u);  /* 0040fc16 LEA EAX,dword ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x40fc19u; recomp_jump(c, 0x40fc25u); return; }  /* 0040fc19 JE 0x40fc25 */
    c->eip = 0x40fc19u; recomp_jump(c, 0x40fc1bu); return;
}
void fn_0040fc1b(X86 *RECOMP_CTX c) {
L_0040fc1b: ;
    c->r[2] = rd32(c->r[0]);  /* 0040fc1b MOV EDX,dword ptr [EAX] */
    {   /* 0040fc1d INC ECX */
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
    {   /* 0040fc1e ADD EAX,0x4 */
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
    {   /* 0040fc21 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { RECOMP_BACKEDGE(c); goto L_0040fc1b; }  /* 0040fc23 JNE 0x40fc1b */
    c->eip = 0x40fc23u; recomp_jump(c, 0x40fc25u); return;
}
void fn_0040fc25(X86 *RECOMP_CTX c) {
    {   /* 0040fc25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc26 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[1] * 4u + 0x4u);  /* 0040fc27 LEA EAX,dword ptr [ECX*0x4 + 0x4] */
    {   /* 0040fc2e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc30 CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fc35u);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40fc35u) return;
    }
    c->eip = 0x40fc30u; recomp_jump(c, 0x40fc35u); return;
}
void fn_0040fc35(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0040fc35 MOV ESI,EAX */
    {   /* 0040fc37 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fc38 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[6];  /* 0040fc3a MOV EBP,ESI */
    if (!c->eflags_zf) { c->eip = 0x40fc3cu; recomp_jump(c, 0x40fc46u); return; }  /* 0040fc3c JNE 0x40fc46 */
    c->eip = 0x40fc3cu; recomp_jump(c, 0x40fc3eu); return;
}
void fn_0040fc3e(X86 *RECOMP_CTX c) {
    {   /* 0040fc3e PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc40 CALL 0x407975 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fc45u);
        recomp_call(c, 0x407975u);
        if (c->eip != 0x40fc45u) return;
    }
    c->eip = 0x40fc40u; recomp_jump(c, 0x40fc45u); return;
}
void fn_0040fc45(X86 *RECOMP_CTX c) {
    {   /* 0040fc45 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = rd32(c->r[7]);  /* 0040fc46 MOV EAX,dword ptr [EDI] */
    c->r[3] = c->r[7];  /* 0040fc48 MOV EBX,EDI */
    {   /* 0040fc4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc61u); return; }  /* 0040fc4c JE 0x40fc61 */
    c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc4eu); return;
}
void fn_0040fc46(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0040fc46 MOV EAX,dword ptr [EDI] */
    c->r[3] = c->r[7];  /* 0040fc48 MOV EBX,EDI */
    {   /* 0040fc4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc61u); return; }  /* 0040fc4c JE 0x40fc61 */
    c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc4eu); return;
}
void fn_0040fc4a(X86 *RECOMP_CTX c) {
    {   /* 0040fc4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc61u); return; }  /* 0040fc4c JE 0x40fc61 */
    c->eip = 0x40fc4cu; recomp_jump(c, 0x40fc4eu); return;
}
void fn_0040fc4e(X86 *RECOMP_CTX c) {
    {   /* 0040fc4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc4f ADD EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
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
    {   /* 0040fc52 CALL 0x40fcde */
        c->r[4] -= 4; wr32(c->r[4], 0x40fc57u);
        recomp_call(c, 0x40fcdeu);
        if (c->eip != 0x40fc57u) return;
    }
    c->eip = 0x40fc52u; recomp_jump(c, 0x40fc57u); return;
}
void fn_0040fc57(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0040fc57 MOV dword ptr [ESI],EAX */
    c->r[0] = rd32(c->r[3]);  /* 0040fc59 MOV EAX,dword ptr [EBX] */
    {   /* 0040fc5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fc5c ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    c->eip = 0x40fc5fu; recomp_jump(c, 0x40fc4au); return;  /* 0040fc5f JMP 0x40fc4a */
}
void fn_0040fc61(X86 *RECOMP_CTX c) {
    {   /* 0040fc61 AND dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[5];  /* 0040fc64 MOV EAX,EBP */
    {   /* 0040fc66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0040fc67 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0040fc68 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0040fc69 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fc6a RET */
}
void fn_0040fc6b(X86 *RECOMP_CTX c) {
    {   /* 0040fc6b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0040fc6c MOV EBP,ESP */
    {   /* 0040fc6e CMP dword ptr [0x41767c],0x0 */
        uint32_t ad_ = 0x41767cu;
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
    if (!c->eflags_zf) { c->eip = 0x40fc75u; recomp_jump(c, 0x40fc86u); return; }  /* 0040fc75 JNE 0x40fc86 */
    c->eip = 0x40fc75u; recomp_jump(c, 0x40fc77u); return;
}
void fn_0040fc77(X86 *RECOMP_CTX c) {
    {   /* 0040fc77 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc7a PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fc7d CALL 0x406510 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fc82u);
        recomp_call(c, 0x406510u);
        if (c->eip != 0x40fc82u) return;
    }
    c->eip = 0x40fc7du; recomp_jump(c, 0x40fc82u); return;
}
void fn_0040fc82(X86 *RECOMP_CTX c) {
    {   /* 0040fc82 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fc83 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fc84 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fc85 RET */
}
void fn_0040fc86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0040fc86 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint32_t)(rd8(c->r[1]))) & 0xffffu);  /* 0040fc89 MOVZX AX,byte ptr [ECX] */
    {   /* 0040fc8d TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc90u; recomp_jump(c, 0x40fcccu); return; }  /* 0040fc90 JE 0x40fccc */
    c->eip = 0x40fc90u; recomp_jump(c, 0x40fc92u); return;
}
void fn_0040fc89(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint32_t)(rd8(c->r[1]))) & 0xffffu);  /* 0040fc89 MOVZX AX,byte ptr [ECX] */
    {   /* 0040fc8d TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc90u; recomp_jump(c, 0x40fcccu); return; }  /* 0040fc90 JE 0x40fccc */
    c->eip = 0x40fc90u; recomp_jump(c, 0x40fc92u); return;
}
void fn_0040fc92(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0040fc92 MOVZX EDX,AL */
    {   /* 0040fc95 TEST byte ptr [EDX + 0x417781],0x4 */
        uint32_t r_ = (rd8((c->r[2] + 0x417781u)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fc9cu; recomp_jump(c, 0x40fcb8u); return; }  /* 0040fc9c JE 0x40fcb8 */
    c->eip = 0x40fc9cu; recomp_jump(c, 0x40fc9eu); return;
}
void fn_0040fc9e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x1u))) & 0xffu);  /* 0040fc9e MOV DL,byte ptr [ECX + 0x1] */
    {   /* 0040fca1 INC ECX */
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
    {   /* 0040fca2 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fca4u; recomp_jump(c, 0x40fcc3u); return; }  /* 0040fca4 JE 0x40fcc3 */
    c->eip = 0x40fca4u; recomp_jump(c, 0x40fca6u); return;
}
void fn_0040fca6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0040fca6 MOVZX EAX,AX */
    c->r[2] = (uint32_t)((uint8_t)c->r[2]);  /* 0040fca9 MOVZX EDX,DL */
    c->r[0] = shl32_f(c, c->r[0], 0x8u);  /* 0040fcac SHL EAX,0x8 */
    {   /* 0040fcaf OR EAX,EDX */
        uint32_t r_ = (c->r[0] | c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fcb1 CMP dword ptr [EBP + 0xc],EAX */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x40fcb4u; recomp_jump(c, 0x40fcc7u); return; }  /* 0040fcb4 JE 0x40fcc7 */
    c->eip = 0x40fcb4u; recomp_jump(c, 0x40fcb6u); return;
}
void fn_0040fcb6(X86 *RECOMP_CTX c) {
    c->eip = 0x40fcb6u; recomp_jump(c, 0x40fcc0u); return;  /* 0040fcb6 JMP 0x40fcc0 */
}
void fn_0040fcb8(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 0040fcb8 MOVZX EDX,AX */
    {   /* 0040fcbb CMP dword ptr [EBP + 0xc],EDX */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x40fcbeu; recomp_jump(c, 0x40fcccu); return; }  /* 0040fcbe JE 0x40fccc */
    c->eip = 0x40fcbeu; recomp_jump(c, 0x40fcc0u); return;
}
void fn_0040fcc0(X86 *RECOMP_CTX c) {
    {   /* 0040fcc0 INC ECX */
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
    c->eip = 0x40fcc1u; recomp_jump(c, 0x40fc89u); return;  /* 0040fcc1 JMP 0x40fc89 */
}
void fn_0040fcc3(X86 *RECOMP_CTX c) {
    {   /* 0040fcc3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fcc5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fcc6 RET */
}
void fn_0040fcc7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xffffffffu);  /* 0040fcc7 LEA EAX,dword ptr [ECX + -0x1] */
    {   /* 0040fcca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fccb RET */
}
void fn_0040fccc(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 0040fccc MOVZX EDX,AX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0040fccf MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0040fcd2 SUB EAX,EDX */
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
    {   /* 0040fcd4 NEG EAX */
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
    {   /* 0040fcd6 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = ~c->r[0];  /* 0040fcd8 NOT EAX */
    {   /* 0040fcda AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fcdc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fcdd RET */
}
void fn_0040fcde(X86 *RECOMP_CTX c) {
    {   /* 0040fcde PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0040fcdf MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0040fce3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x40fce5u; recomp_jump(c, 0x40fd05u); return; }  /* 0040fce5 JE 0x40fd05 */
    c->eip = 0x40fce5u; recomp_jump(c, 0x40fce7u); return;
}
void fn_0040fce7(X86 *RECOMP_CTX c) {
    {   /* 0040fce7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fce8 CALL 0x407f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fcedu);
        recomp_call(c, 0x407f10u);
        if (c->eip != 0x40fcedu) return;
    }
    c->eip = 0x40fce8u; recomp_jump(c, 0x40fcedu); return;
}
void fn_0040fced(X86 *RECOMP_CTX c) {
    {   /* 0040fced INC EAX */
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
    {   /* 0040fcee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fcef CALL 0x406f96 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fcf4u);
        recomp_call(c, 0x406f96u);
        if (c->eip != 0x40fcf4u) return;
    }
    c->eip = 0x40fcefu; recomp_jump(c, 0x40fcf4u); return;
}
void fn_0040fcf4(X86 *RECOMP_CTX c) {
    {   /* 0040fcf4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fcf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fcf7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x40fcf8u; recomp_jump(c, 0x40fd05u); return; }  /* 0040fcf8 JE 0x40fd05 */
    c->eip = 0x40fcf8u; recomp_jump(c, 0x40fcfau); return;
}
void fn_0040fcfa(X86 *RECOMP_CTX c) {
    {   /* 0040fcfa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fcfb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0040fcfc CALL 0x40a7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x40fd01u);
        recomp_call(c, 0x40a7f0u);
        if (c->eip != 0x40fd01u) return;
    }
    c->eip = 0x40fcfcu; recomp_jump(c, 0x40fd01u); return;
}
void fn_0040fd01(X86 *RECOMP_CTX c) {
    {   /* 0040fd01 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fd02 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0040fd03 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fd04 RET */
}
void fn_0040fd05(X86 *RECOMP_CTX c) {
    {   /* 0040fd05 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0040fd07 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0040fd08 RET */
}