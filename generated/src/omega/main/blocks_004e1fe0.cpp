#include "x86.h"
#include "intrinsics.h"
#define TAIL_FN(addr) recomp_jump(c,0x##addr)
#include <setjmp.h>
jmp_buf *recomp_seh_frame_enter(X86*);
void recomp_seh_land(X86*);
void recomp_seh_frame_leave(X86*);

void omegaEnter(X86*,unsigned);
void fn_004e1fe0(X86 *RECOMP_CTX c) {
    {   /* 004e1fe0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 004e1fe1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 004e1fe5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 004e1fe6 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 004e1fea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004e1feb MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004e1fef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004e1ff0 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 004e1ff4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e1ff5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[3];  /* 004e1ff6 MOV EDX,EBX */
    c->r[1] = c->r[6];  /* 004e1ff8 MOV ECX,ESI */
    {   /* 004e1ffa CALL 0x622b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e1fffu);
        recomp_call(c, 0x622b50u);
        if (c->eip != 0x4e1fffu) return;
    }
    c->eip = 0x4e1ffau; recomp_jump(c, 0x4e1fffu); return;
}
void fn_004e1fff(X86 *RECOMP_CTX c) {
    {   /* 004e1fff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2001u; recomp_jump(c, 0x4e23b5u); return; }  /* 004e2001 JNE 0x4e23b5 */
    c->eip = 0x4e2001u; recomp_jump(c, 0x4e2007u); return;
}
void fn_004e2007(X86 *RECOMP_CTX c) {
    {   /* 004e2007 SUB EBX,0x111 */
        uint32_t a_ = c->r[3], b_ = 0x111u;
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
    if (c->eflags_zf) { c->eip = 0x4e200du; recomp_jump(c, 0x4e233au); return; }  /* 004e200d JE 0x4e233a */
    c->eip = 0x4e200du; recomp_jump(c, 0x4e2013u); return;
}
void fn_004e2013(X86 *RECOMP_CTX c) {
    {   /* 004e2013 SUB EBX,0x3 */
        uint32_t a_ = c->r[3], b_ = 0x3u;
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
    if (c->eflags_zf) { c->eip = 0x4e2016u; recomp_jump(c, 0x4e2278u); return; }  /* 004e2016 JE 0x4e2278 */
    c->eip = 0x4e2016u; recomp_jump(c, 0x4e201cu); return;
}
void fn_004e201c(X86 *RECOMP_CTX c) {
    {   /* 004e201c SUB EBX,0x383 */
        uint32_t a_ = c->r[3], b_ = 0x383u;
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
    if (!c->eflags_zf) { c->eip = 0x4e2022u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e2022 JNE 0x4e23b3 */
    c->eip = 0x4e2022u; recomp_jump(c, 0x4e2028u); return;
}
void fn_004e2028(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x7e14a8u);  /* 004e2028 MOV EDI,dword ptr [0x7e14a8] */
    {   /* 004e202e PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2033 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2034 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2036u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2036u) return;
    }
    c->eip = 0x4e2034u; recomp_jump(c, 0x4e2036u); return;
}
void fn_004e2036(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa8b238u);  /* 004e2036 MOV ECX,dword ptr [0xa8b238] */
    c->r[5] = rd32(0x7e1498u);  /* 004e203c MOV EBP,dword ptr [0x7e1498] */
    c->r[3] = rd32(0x7e14a4u);  /* 004e2042 MOV EBX,dword ptr [0x7e14a4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 004e2048 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 004e204c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e204eu; recomp_jump(c, 0x4e207bu); return; }  /* 004e204e JNE 0x4e207b */
    c->eip = 0x4e204eu; recomp_jump(c, 0x4e2050u); return;
}
void fn_004e2050(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xa8eddcu)) & 0xffu);  /* 004e2050 MOV CL,byte ptr [0xa8eddc] */
    {   /* 004e2056 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2058u; recomp_jump(c, 0x4e207bu); return; }  /* 004e2058 JNE 0x4e207b */
    c->eip = 0x4e2058u; recomp_jump(c, 0x4e205au); return;
}
void fn_004e205a(X86 *RECOMP_CTX c) {
    {   /* 004e205a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e205c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e205d CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e205fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e205fu) return;
    }
    c->eip = 0x4e205du; recomp_jump(c, 0x4e205fu); return;
}
void fn_004e205f(X86 *RECOMP_CTX c) {
    {   /* 004e205f PUSH 0x714 */
        uint32_t v_ = 0x714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2064 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2065 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2067u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2067u) return;
    }
    c->eip = 0x4e2065u; recomp_jump(c, 0x4e2067u); return;
}
void fn_004e2067(X86 *RECOMP_CTX c) {
    {   /* 004e2067 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2069 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e206a CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e206cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e206cu) return;
    }
    c->eip = 0x4e206au; recomp_jump(c, 0x4e206cu); return;
}
void fn_004e206c(X86 *RECOMP_CTX c) {
    {   /* 004e206c PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2071 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2072 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2074u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2074u) return;
    }
    c->eip = 0x4e2072u; recomp_jump(c, 0x4e2074u); return;
}
void fn_004e2074(X86 *RECOMP_CTX c) {
    {   /* 004e2074 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2076 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2077 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2079u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2079u) return;
    }
    c->eip = 0x4e2077u; recomp_jump(c, 0x4e2079u); return;
}
void fn_004e2079(X86 *RECOMP_CTX c) {
    c->eip = 0x4e2079u; recomp_jump(c, 0x4e20bau); return;  /* 004e2079 JMP 0x4e20ba */
}
void fn_004e207b(X86 *RECOMP_CTX c) {
    {   /* 004e207b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e207du; recomp_jump(c, 0x4e20bau); return; }  /* 004e207d JE 0x4e20ba */
    c->eip = 0x4e207du; recomp_jump(c, 0x4e207fu); return;
}
void fn_004e207f(X86 *RECOMP_CTX c) {
    {   /* 004e207f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2081 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2083 PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2088 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2089 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e208bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e208bu) return;
    }
    c->eip = 0x4e2089u; recomp_jump(c, 0x4e208bu); return;
}
void fn_004e208b(X86 *RECOMP_CTX c) {
    {   /* 004e208b PUSH 0x60000 */
        uint32_t v_ = 0x60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2090 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004e2092 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004e2096 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e209b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e209c CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e209eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e209eu) return;
    }
    c->eip = 0x4e209cu; recomp_jump(c, 0x4e209eu); return;
}
void fn_004e209e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa8eb60u);  /* 004e209e MOV EDX,dword ptr [0xa8eb60] */
    c->r[1] = 0x6u;  /* 004e20a4 MOV ECX,0x6 */
    {   /* 004e20a9 SUB ECX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 004e20ab MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 004e20af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20b2 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20b7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20b8 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20bau) return;
    }
    c->eip = 0x4e20b8u; recomp_jump(c, 0x4e20bau); return;
}
void fn_004e20ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa8b538u);  /* 004e20ba MOV EAX,dword ptr [0xa8b538] */
    {   /* 004e20bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e20c1u; recomp_jump(c, 0x4e211au); return; }  /* 004e20c1 JE 0x4e211a */
    c->eip = 0x4e20c1u; recomp_jump(c, 0x4e20c3u); return;
}
void fn_004e20c3(X86 *RECOMP_CTX c) {
    {   /* 004e20c3 PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20c9 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20cbu) return;
    }
    c->eip = 0x4e20c9u; recomp_jump(c, 0x4e20cbu); return;
}
void fn_004e20cb(X86 *RECOMP_CTX c) {
    {   /* 004e20cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20ce CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20d0u) return;
    }
    c->eip = 0x4e20ceu; recomp_jump(c, 0x4e20d0u); return;
}
void fn_004e20d0(X86 *RECOMP_CTX c) {
    {   /* 004e20d0 PUSH 0x714 */
        uint32_t v_ = 0x714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20d6 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20d8u) return;
    }
    c->eip = 0x4e20d6u; recomp_jump(c, 0x4e20d8u); return;
}
void fn_004e20d8(X86 *RECOMP_CTX c) {
    {   /* 004e20d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20db CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20ddu) return;
    }
    c->eip = 0x4e20dbu; recomp_jump(c, 0x4e20ddu); return;
}
void fn_004e20dd(X86 *RECOMP_CTX c) {
    {   /* 004e20dd PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20e3 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20e5u) return;
    }
    c->eip = 0x4e20e3u; recomp_jump(c, 0x4e20e5u); return;
}
void fn_004e20e5(X86 *RECOMP_CTX c) {
    {   /* 004e20e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20e8 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20eau) return;
    }
    c->eip = 0x4e20e8u; recomp_jump(c, 0x4e20eau); return;
}
void fn_004e20ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa8b538u);  /* 004e20ea MOV EAX,dword ptr [0xa8b538] */
    {   /* 004e20ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e20f1u; recomp_jump(c, 0x4e211au); return; }  /* 004e20f1 JE 0x4e211a */
    c->eip = 0x4e20f1u; recomp_jump(c, 0x4e20f3u); return;
}
void fn_004e20f3(X86 *RECOMP_CTX c) {
    {   /* 004e20f3 PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20f9 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e20fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e20fbu) return;
    }
    c->eip = 0x4e20f9u; recomp_jump(c, 0x4e20fbu); return;
}
void fn_004e20fb(X86 *RECOMP_CTX c) {
    {   /* 004e20fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e20fe CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2100u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2100u) return;
    }
    c->eip = 0x4e20feu; recomp_jump(c, 0x4e2100u); return;
}
void fn_004e2100(X86 *RECOMP_CTX c) {
    {   /* 004e2100 PUSH 0x714 */
        uint32_t v_ = 0x714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2105 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2106 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2108u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2108u) return;
    }
    c->eip = 0x4e2106u; recomp_jump(c, 0x4e2108u); return;
}
void fn_004e2108(X86 *RECOMP_CTX c) {
    {   /* 004e2108 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e210a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e210b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e210du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e210du) return;
    }
    c->eip = 0x4e210bu; recomp_jump(c, 0x4e210du); return;
}
void fn_004e210d(X86 *RECOMP_CTX c) {
    {   /* 004e210d PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2112 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2113 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2115u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2115u) return;
    }
    c->eip = 0x4e2113u; recomp_jump(c, 0x4e2115u); return;
}
void fn_004e2115(X86 *RECOMP_CTX c) {
    {   /* 004e2115 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2117 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2118 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x4e211au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e211au) return;
    }
    c->eip = 0x4e2118u; recomp_jump(c, 0x4e211au); return;
}
void fn_004e211a(X86 *RECOMP_CTX c) {
    {   /* 004e211a PUSH 0x52a */
        uint32_t v_ = 0x52au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e211f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2120 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2122u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2122u) return;
    }
    c->eip = 0x4e2120u; recomp_jump(c, 0x4e2122u); return;
}
void fn_004e2122(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004e2122 MOV EBP,EAX */
    {   /* 004e2124 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e2126u; recomp_jump(c, 0x4e215bu); return; }  /* 004e2126 JE 0x4e215b */
    c->eip = 0x4e2126u; recomp_jump(c, 0x4e2128u); return;
}
void fn_004e2128(X86 *RECOMP_CTX c) {
    {   /* 004e2128 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e212a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e212c PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2131 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2132 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2134u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2134u) return;
    }
    c->eip = 0x4e2132u; recomp_jump(c, 0x4e2134u); return;
}
void fn_004e2134(X86 *RECOMP_CTX c) {
    {   /* 004e2134 PUSH 0x60000 */
        uint32_t v_ = 0x60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2139 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e213b PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2140 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2141 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2143u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2143u) return;
    }
    c->eip = 0x4e2141u; recomp_jump(c, 0x4e2143u); return;
}
void fn_004e2143(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xa8eb70u);  /* 004e2143 MOV EDX,dword ptr [0xa8eb70] */
    c->r[0] = 0x6u;  /* 004e2149 MOV EAX,0x6 */
    {   /* 004e214e SUB EAX,EDX */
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
    {   /* 004e2150 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2151 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2153 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2158 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2159 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e215bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e215bu) return;
    }
    c->eip = 0x4e2159u; recomp_jump(c, 0x4e215bu); return;
}
void fn_004e215b(X86 *RECOMP_CTX c) {
    {   /* 004e215b PUSH 0x52b */
        uint32_t v_ = 0x52bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2160 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2161 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2163u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2163u) return;
    }
    c->eip = 0x4e2161u; recomp_jump(c, 0x4e2163u); return;
}
void fn_004e2163(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004e2163 MOV EBP,EAX */
    {   /* 004e2165 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e2167u; recomp_jump(c, 0x4e2195u); return; }  /* 004e2167 JE 0x4e2195 */
    c->eip = 0x4e2167u; recomp_jump(c, 0x4e2169u); return;
}
void fn_004e2169(X86 *RECOMP_CTX c) {
    {   /* 004e2169 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e216b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e216d PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2172 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2173 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2175u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2175u) return;
    }
    c->eip = 0x4e2173u; recomp_jump(c, 0x4e2175u); return;
}
void fn_004e2175(X86 *RECOMP_CTX c) {
    {   /* 004e2175 PUSH 0x20000 */
        uint32_t v_ = 0x20000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e217a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e217c PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2181 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2182 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2184u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2184u) return;
    }
    c->eip = 0x4e2182u; recomp_jump(c, 0x4e2184u); return;
}
void fn_004e2184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa8eb78u);  /* 004e2184 MOV ECX,dword ptr [0xa8eb78] */
    {   /* 004e218a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e218b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e218d PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2192 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2193 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2195u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2195u) return;
    }
    c->eip = 0x4e2193u; recomp_jump(c, 0x4e2195u); return;
}
void fn_004e2195(X86 *RECOMP_CTX c) {
    {   /* 004e2195 PUSH 0x601 */
        uint32_t v_ = 0x601u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e219a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e219b CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e219du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e219du) return;
    }
    c->eip = 0x4e219bu; recomp_jump(c, 0x4e219du); return;
}
void fn_004e219d(X86 *RECOMP_CTX c) {
    {   /* 004e219d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e219fu; recomp_jump(c, 0x4e21b9u); return; }  /* 004e219f JE 0x4e21b9 */
    c->eip = 0x4e219fu; recomp_jump(c, 0x4e21a1u); return;
}
void fn_004e21a1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xa8eb7eu)) & 0xffu);  /* 004e21a1 MOV CL,byte ptr [0xa8eb7e] */
    {   /* 004e21a7 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e21a9 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004e21ab SETNE DL */
    {   /* 004e21ae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21b1 PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21b7 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e21b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e21b9u) return;
    }
    c->eip = 0x4e21b7u; recomp_jump(c, 0x4e21b9u); return;
}
void fn_004e21b9(X86 *RECOMP_CTX c) {
    {   /* 004e21b9 PUSH 0x604 */
        uint32_t v_ = 0x604u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21be PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21bf CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e21c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e21c1u) return;
    }
    c->eip = 0x4e21bfu; recomp_jump(c, 0x4e21c1u); return;
}
void fn_004e21c1(X86 *RECOMP_CTX c) {
    {   /* 004e21c1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e21c3u; recomp_jump(c, 0x4e21ddu); return; }  /* 004e21c3 JE 0x4e21dd */
    c->eip = 0x4e21c3u; recomp_jump(c, 0x4e21c5u); return;
}
void fn_004e21c5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xa8eb7fu)) & 0xffu);  /* 004e21c5 MOV DL,byte ptr [0xa8eb7f] */
    {   /* 004e21cb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e21cd TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004e21cf SETNE CL */
    {   /* 004e21d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21d4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21d5 PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21db CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e21ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e21ddu) return;
    }
    c->eip = 0x4e21dbu; recomp_jump(c, 0x4e21ddu); return;
}
void fn_004e21dd(X86 *RECOMP_CTX c) {
    {   /* 004e21dd PUSH 0x602 */
        uint32_t v_ = 0x602u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21e3 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e21e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e21e5u) return;
    }
    c->eip = 0x4e21e3u; recomp_jump(c, 0x4e21e5u); return;
}
void fn_004e21e5(X86 *RECOMP_CTX c) {
    {   /* 004e21e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e21e7u; recomp_jump(c, 0x4e2201u); return; }  /* 004e21e7 JE 0x4e2201 */
    c->eip = 0x4e21e7u; recomp_jump(c, 0x4e21e9u); return;
}
void fn_004e21e9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xa8eb80u)) & 0xffu);  /* 004e21e9 MOV CL,byte ptr [0xa8eb80] */
    {   /* 004e21ef XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e21f1 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004e21f3 SETNE DL */
    {   /* 004e21f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21f9 PUSH 0xf1 */
        uint32_t v_ = 0xf1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e21ff CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2201u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2201u) return;
    }
    c->eip = 0x4e21ffu; recomp_jump(c, 0x4e2201u); return;
}
void fn_004e2201(X86 *RECOMP_CTX c) {
    {   /* 004e2201 CMP byte ptr [0xa8e9a0],0x1 */
        uint32_t ad_ = 0xa8e9a0u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2208u; recomp_jump(c, 0x4e2232u); return; }  /* 004e2208 JNE 0x4e2232 */
    c->eip = 0x4e2208u; recomp_jump(c, 0x4e220au); return;
}
void fn_004e220a(X86 *RECOMP_CTX c) {
    {   /* 004e220a PUSH 0x52d */
        uint32_t v_ = 0x52du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e220f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2210 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2212u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2212u) return;
    }
    c->eip = 0x4e2210u; recomp_jump(c, 0x4e2212u); return;
}
void fn_004e2212(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004e2212 MOV ESI,EAX */
    {   /* 004e2214 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e2216u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e2216 JE 0x4e23b3 */
    c->eip = 0x4e2216u; recomp_jump(c, 0x4e221cu); return;
}
void fn_004e221c(X86 *RECOMP_CTX c) {
    {   /* 004e221c CALL 0x407000 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e2221u);
        recomp_call(c, 0x407000u);
        if (c->eip != 0x4e2221u) return;
    }
    c->eip = 0x4e221cu; recomp_jump(c, 0x4e2221u); return;
}
void fn_004e2221(X86 *RECOMP_CTX c) {
    {   /* 004e2221 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2222 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2223 CALL dword ptr [0x7e14a0] */
        uint32_t t_ = rd32(0x7e14a0u);
        c->r[4] -= 4; wr32(c->r[4], 0x4e2229u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2229u) return;
    }
    c->eip = 0x4e2223u; recomp_jump(c, 0x4e2229u); return;
}
void fn_004e2229(X86 *RECOMP_CTX c) {
    {   /* 004e2229 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e222a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e222b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e222c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e222e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e222f RET 0x10 */
}
void fn_004e2232(X86 *RECOMP_CTX c) {
    {   /* 004e2232 PUSH 0x50f */
        uint32_t v_ = 0x50fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2237 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2238 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x4e223au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e223au) return;
    }
    c->eip = 0x4e2238u; recomp_jump(c, 0x4e223au); return;
}
void fn_004e223a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004e223a MOV ESI,EAX */
    {   /* 004e223c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e223eu; recomp_jump(c, 0x4e23b3u); return; }  /* 004e223e JE 0x4e23b3 */
    c->eip = 0x4e223eu; recomp_jump(c, 0x4e2244u); return;
}
void fn_004e2244(X86 *RECOMP_CTX c) {
    {   /* 004e2244 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2246 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2248 PUSH 0x4ac */
        uint32_t v_ = 0x4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e224d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e224e CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2250u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2250u) return;
    }
    c->eip = 0x4e224eu; recomp_jump(c, 0x4e2250u); return;
}
void fn_004e2250(X86 *RECOMP_CTX c) {
    {   /* 004e2250 PUSH 0x20000 */
        uint32_t v_ = 0x20000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2255 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2257 PUSH 0x406 */
        uint32_t v_ = 0x406u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e225c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e225d CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e225fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e225fu) return;
    }
    c->eip = 0x4e225du; recomp_jump(c, 0x4e225fu); return;
}
void fn_004e225f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xa8eb64u);  /* 004e225f MOV EAX,dword ptr [0xa8eb64] */
    {   /* 004e2264 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2265 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2267 PUSH 0x405 */
        uint32_t v_ = 0x405u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e226c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e226d CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e226fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e226fu) return;
    }
    c->eip = 0x4e226du; recomp_jump(c, 0x4e226fu); return;
}
void fn_004e226f(X86 *RECOMP_CTX c) {
    {   /* 004e226f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e2270 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e2271 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e2272 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e2274 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e2275 RET 0x10 */
}
void fn_004e2278(X86 *RECOMP_CTX c) {
    {   /* 004e2278 CMP DI,0x5 */
        uint32_t a_ = (uint16_t)c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e227cu; recomp_jump(c, 0x4e23b3u); return; }  /* 004e227c JNE 0x4e23b3 */
    c->eip = 0x4e227cu; recomp_jump(c, 0x4e2282u); return;
}
void fn_004e2282(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0x7e14a8u);  /* 004e2282 MOV EBX,dword ptr [0x7e14a8] */
    {   /* 004e2288 PUSH 0x529 */
        uint32_t v_ = 0x529u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e228d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = shr32_f(c, c->r[7], 0x10u);  /* 004e228e SHR EDI,0x10 */
    {   /* 004e2291 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2293u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2293u) return;
    }
    c->eip = 0x4e2291u; recomp_jump(c, 0x4e2293u); return;
}
void fn_004e2293(X86 *RECOMP_CTX c) {
    {   /* 004e2293 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2295u; recomp_jump(c, 0x4e22a5u); return; }  /* 004e2295 JNE 0x4e22a5 */
    c->eip = 0x4e2295u; recomp_jump(c, 0x4e2297u); return;
}
void fn_004e2297(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x822730u));  /* 004e2297 MOV EDI,dword ptr [EDI*0x4 + 0x822730] */
    {   /* 004e229e PUSH 0x671 */
        uint32_t v_ = 0x671u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4e22a3u; recomp_jump(c, 0x4e2302u); return;  /* 004e22a3 JMP 0x4e2302 */
}
void fn_004e22a5(X86 *RECOMP_CTX c) {
    {   /* 004e22a5 PUSH 0x52a */
        uint32_t v_ = 0x52au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22ab CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e22adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e22adu) return;
    }
    c->eip = 0x4e22abu; recomp_jump(c, 0x4e22adu); return;
}
void fn_004e22ad(X86 *RECOMP_CTX c) {
    {   /* 004e22ad CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e22afu; recomp_jump(c, 0x4e22bfu); return; }  /* 004e22af JNE 0x4e22bf */
    c->eip = 0x4e22afu; recomp_jump(c, 0x4e22b1u); return;
}
void fn_004e22b1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x82274cu));  /* 004e22b1 MOV EDI,dword ptr [EDI*0x4 + 0x82274c] */
    {   /* 004e22b8 PUSH 0x672 */
        uint32_t v_ = 0x672u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4e22bdu; recomp_jump(c, 0x4e2302u); return;  /* 004e22bd JMP 0x4e2302 */
}
void fn_004e22bf(X86 *RECOMP_CTX c) {
    {   /* 004e22bf PUSH 0x52b */
        uint32_t v_ = 0x52bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22c5 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e22c7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e22c7u) return;
    }
    c->eip = 0x4e22c5u; recomp_jump(c, 0x4e22c7u); return;
}
void fn_004e22c7(X86 *RECOMP_CTX c) {
    {   /* 004e22c7 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e22c9u; recomp_jump(c, 0x4e22d9u); return; }  /* 004e22c9 JNE 0x4e22d9 */
    c->eip = 0x4e22c9u; recomp_jump(c, 0x4e22cbu); return;
}
void fn_004e22cb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x822768u));  /* 004e22cb MOV EDI,dword ptr [EDI*0x4 + 0x822768] */
    {   /* 004e22d2 PUSH 0x673 */
        uint32_t v_ = 0x673u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4e22d7u; recomp_jump(c, 0x4e2302u); return;  /* 004e22d7 JMP 0x4e2302 */
}
void fn_004e22d9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xa8e9a0u)) & 0xffu);  /* 004e22d9 MOV AL,byte ptr [0xa8e9a0] */
    {   /* 004e22de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e22e0u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e22e0 JNE 0x4e23b3 */
    c->eip = 0x4e22e0u; recomp_jump(c, 0x4e22e6u); return;
}
void fn_004e22e6(X86 *RECOMP_CTX c) {
    {   /* 004e22e6 PUSH 0x50f */
        uint32_t v_ = 0x50fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22eb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e22ec CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e22eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e22eeu) return;
    }
    c->eip = 0x4e22ecu; recomp_jump(c, 0x4e22eeu); return;
}
void fn_004e22ee(X86 *RECOMP_CTX c) {
    {   /* 004e22ee CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e22f0u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e22f0 JNE 0x4e23b3 */
    c->eip = 0x4e22f0u; recomp_jump(c, 0x4e22f6u); return;
}
void fn_004e22f6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] * 4u + 0x822774u));  /* 004e22f6 MOV EDI,dword ptr [EDI*0x4 + 0x822774] */
    {   /* 004e22fd PUSH 0x670 */
        uint32_t v_ = 0x670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2302 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2303 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2305u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2305u) return;
    }
    c->eip = 0x4e2303u; recomp_jump(c, 0x4e2305u); return;
}
void fn_004e2302(X86 *RECOMP_CTX c) {
    {   /* 004e2302 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2303 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x4e2305u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2305u) return;
    }
    c->eip = 0x4e2303u; recomp_jump(c, 0x4e2305u); return;
}
void fn_004e2305(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004e2305 MOV ESI,EAX */
    {   /* 004e2307 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4e2309u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e2309 JE 0x4e23b3 */
    c->eip = 0x4e2309u; recomp_jump(c, 0x4e230fu); return;
}
void fn_004e230f(X86 *RECOMP_CTX c) {
    {   /* 004e230f PUSH 0x1b2 */
        uint32_t v_ = 0x1b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2314 PUSH 0x822848 */
        uint32_t v_ = 0x822848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2319 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 004e231b MOV ECX,EDI */
    {   /* 004e231d CALL 0x734e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4e2322u);
        recomp_call(c, 0x734e60u);
        if (c->eip != 0x4e2322u) return;
    }
    c->eip = 0x4e231du; recomp_jump(c, 0x4e2322u); return;
}
void fn_004e2322(X86 *RECOMP_CTX c) {
    {   /* 004e2322 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2323 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e2325 PUSH 0x4b2 */
        uint32_t v_ = 0x4b2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e232a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e232b CALL dword ptr [0x7e14a4] */
        uint32_t t_ = rd32(0x7e14a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x4e2331u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2331u) return;
    }
    c->eip = 0x4e232bu; recomp_jump(c, 0x4e2331u); return;
}
void fn_004e2331(X86 *RECOMP_CTX c) {
    {   /* 004e2331 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e2332 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e2333 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e2334 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e2336 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e2337 RET 0x10 */
}
void fn_004e233a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 004e233a MOV EBX,EDI */
    {   /* 004e233c PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004e233e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0x10u);  /* 004e233f SHR EBX,0x10 */
    {   /* 004e2342 CALL dword ptr [0x7e1474] */
        uint32_t t_ = rd32(0x7e1474u);
        c->r[4] -= 4; wr32(c->r[4], 0x4e2348u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x4e2348u) return;
    }
    c->eip = 0x4e2342u; recomp_jump(c, 0x4e2348u); return;
}
void fn_004e2348(X86 *RECOMP_CTX c) {
    {   /* 004e2348 AND EDI,0xffff */
        uint32_t r_ = (c->r[7] & 0xffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e234e SUB EDI,0x52c */
        uint32_t a_ = c->r[7], b_ = 0x52cu;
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
    if (c->eflags_zf) { c->eip = 0x4e2354u; recomp_jump(c, 0x4e2396u); return; }  /* 004e2354 JE 0x4e2396 */
    c->eip = 0x4e2354u; recomp_jump(c, 0x4e2356u); return;
}
void fn_004e2356(X86 *RECOMP_CTX c) {
    {   /* 004e2356 DEC EDI */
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
    if (c->eflags_zf) { c->eip = 0x4e2357u; recomp_jump(c, 0x4e2370u); return; }  /* 004e2357 JE 0x4e2370 */
    c->eip = 0x4e2357u; recomp_jump(c, 0x4e2359u); return;
}
void fn_004e2359(X86 *RECOMP_CTX c) {
    {   /* 004e2359 SUB EDI,0x159 */
        uint32_t a_ = c->r[7], b_ = 0x159u;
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
    if (!c->eflags_zf) { c->eip = 0x4e235fu; recomp_jump(c, 0x4e23b3u); return; }  /* 004e235f JNE 0x4e23b3 */
    c->eip = 0x4e235fu; recomp_jump(c, 0x4e2361u); return;
}
void fn_004e2361(X86 *RECOMP_CTX c) {
    {   /* 004e2361 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e2362 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004e2363 MOV dword ptr [EAX],0x1 */
    {   /* 004e2369 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e236a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e236c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e236d RET 0x10 */
}
void fn_004e2370(X86 *RECOMP_CTX c) {
    {   /* 004e2370 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2372u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e2372 JNE 0x4e23b3 */
    c->eip = 0x4e2372u; recomp_jump(c, 0x4e2374u); return;
}
void fn_004e2374(X86 *RECOMP_CTX c) {
    {   /* 004e2374 CMP byte ptr [0xa8e9a0],0x1 */
        uint32_t ad_ = 0xa8e9a0u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e237bu; recomp_jump(c, 0x4e23b3u); return; }  /* 004e237b JNE 0x4e23b3 */
    c->eip = 0x4e237bu; recomp_jump(c, 0x4e237du); return;
}
void fn_004e237d(X86 *RECOMP_CTX c) {
    {   /* 004e237d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(0xa8eda0u, (uint32_t)(0x6u));  /* 004e237e MOV dword ptr [0xa8eda0],0x6 */
    {   /* 004e2388 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004e2389 MOV dword ptr [EAX],0x1 */
    {   /* 004e238f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e2390 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e2392 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e2393 RET 0x10 */
}
void fn_004e2396(X86 *RECOMP_CTX c) {
    {   /* 004e2396 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e2398u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e2398 JNE 0x4e23b3 */
    c->eip = 0x4e2398u; recomp_jump(c, 0x4e239au); return;
}
void fn_004e239a(X86 *RECOMP_CTX c) {
    {   /* 004e239a CMP byte ptr [0xa8e9a0],0x1 */
        uint32_t ad_ = 0xa8e9a0u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4e23a1u; recomp_jump(c, 0x4e23b3u); return; }  /* 004e23a1 JNE 0x4e23b3 */
    c->eip = 0x4e23a1u; recomp_jump(c, 0x4e23a3u); return;
}
void fn_004e23a3(X86 *RECOMP_CTX c) {
    wr32(0xa8eda0u, (uint32_t)(0x4u));  /* 004e23a3 MOV dword ptr [0xa8eda0],0x4 */
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004e23ad MOV dword ptr [EAX],0x1 */
    {   /* 004e23b3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e23b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e23b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e23b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e23b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e23b9 RET 0x10 */
}
void fn_004e23b3(X86 *RECOMP_CTX c) {
    {   /* 004e23b3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004e23b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e23b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e23b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e23b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e23b9 RET 0x10 */
}
void fn_004e23b5(X86 *RECOMP_CTX c) {
    {   /* 004e23b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004e23b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004e23b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004e23b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 004e23b9 RET 0x10 */
}
void fn_00558cb0(X86 *RECOMP_CTX c) {
    {   /* 00558cb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 00558cb1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 00558cb5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 00558cb6 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 00558cba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00558cbb MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00558cbf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 00558cc0 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 00558cc4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558cc5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[3];  /* 00558cc6 MOV EDX,EBX */
    c->r[1] = c->r[6];  /* 00558cc8 MOV ECX,ESI */
    {   /* 00558cca CALL 0x622b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x558ccfu);
        recomp_call(c, 0x622b50u);
        if (c->eip != 0x558ccfu) return;
    }
    c->eip = 0x558ccau; recomp_jump(c, 0x558ccfu); return;
}
void fn_00558ccf(X86 *RECOMP_CTX c) {
    {   /* 00558ccf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x558cd1u; recomp_jump(c, 0x558dc0u); return; }  /* 00558cd1 JNE 0x558dc0 */
    c->eip = 0x558cd1u; recomp_jump(c, 0x558cd7u); return;
}
void fn_00558cd7(X86 *RECOMP_CTX c) {
    {   /* 00558cd7 CMP EBX,0x216 */
        uint32_t a_ = c->r[3], b_ = 0x216u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x558cddu; recomp_jump(c, 0x558d74u); return; }  /* 00558cdd JA 0x558d74 */
    c->eip = 0x558cddu; recomp_jump(c, 0x558ce3u); return;
}
void fn_00558ce3(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x558ce3u; recomp_jump(c, 0x558d5eu); return; }  /* 00558ce3 JE 0x558d5e */
    c->eip = 0x558ce3u; recomp_jump(c, 0x558ce5u); return;
}
void fn_00558ce5(X86 *RECOMP_CTX c) {
    {   /* 00558ce5 CMP EBX,0xf */
        uint32_t a_ = c->r[3], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x558ce8u; recomp_jump(c, 0x558d4bu); return; }  /* 00558ce8 JE 0x558d4b */
    c->eip = 0x558ce8u; recomp_jump(c, 0x558ceau); return;
}
void fn_00558cea(X86 *RECOMP_CTX c) {
    {   /* 00558cea CMP EBX,0x111 */
        uint32_t a_ = c->r[3], b_ = 0x111u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x558cf0u; recomp_jump(c, 0x558dbeu); return; }  /* 00558cf0 JNE 0x558dbe */
    c->eip = 0x558cf0u; recomp_jump(c, 0x558cf6u); return;
}
void fn_00558cf6(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 00558cf6 MOV EBX,EDI */
    {   /* 00558cf8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558cfa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = shr32_f(c, c->r[3], 0x10u);  /* 00558cfb SHR EBX,0x10 */
    {   /* 00558cfe CALL dword ptr [0x7e1474] */
        uint32_t t_ = rd32(0x7e1474u);
        c->r[4] -= 4; wr32(c->r[4], 0x558d04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x558d04u) return;
    }
    c->eip = 0x558cfeu; recomp_jump(c, 0x558d04u); return;
}
void fn_00558d04(X86 *RECOMP_CTX c) {
    {   /* 00558d04 AND EDI,0xffff */
        uint32_t r_ = (c->r[7] & 0xffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00558d0a SUB EDI,0x686 */
        uint32_t a_ = c->r[7], b_ = 0x686u;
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
    if (c->eflags_zf) { c->eip = 0x558d10u; recomp_jump(c, 0x558d33u); return; }  /* 00558d10 JE 0x558d33 */
    c->eip = 0x558d10u; recomp_jump(c, 0x558d12u); return;
}
void fn_00558d12(X86 *RECOMP_CTX c) {
    {   /* 00558d12 SUB EDI,0x42 */
        uint32_t a_ = c->r[7], b_ = 0x42u;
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
    if (!c->eflags_zf) { c->eip = 0x558d15u; recomp_jump(c, 0x558dbeu); return; }  /* 00558d15 JNE 0x558dbe */
    c->eip = 0x558d15u; recomp_jump(c, 0x558d1bu); return;
}
void fn_00558d1b(X86 *RECOMP_CTX c) {
    {   /* 00558d1b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x558d1du; recomp_jump(c, 0x558dbeu); return; }  /* 00558d1d JNE 0x558dbe */
    c->eip = 0x558d1du; recomp_jump(c, 0x558d23u); return;
}
void fn_00558d23(X86 *RECOMP_CTX c) {
    {   /* 00558d23 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558d24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(0x1u));  /* 00558d25 MOV dword ptr [EAX + 0x18],0x1 */
    {   /* 00558d2c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00558d2d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00558d2f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558d30 RET 0x10 */
}
void fn_00558d33(X86 *RECOMP_CTX c) {
    {   /* 00558d33 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x558d35u; recomp_jump(c, 0x558dbeu); return; }  /* 00558d35 JNE 0x558dbe */
    c->eip = 0x558d35u; recomp_jump(c, 0x558d3bu); return;
}
void fn_00558d3b(X86 *RECOMP_CTX c) {
    {   /* 00558d3b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558d3c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x18u), (uint32_t)(0x2u));  /* 00558d3d MOV dword ptr [EAX + 0x18],0x2 */
    {   /* 00558d44 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00558d45 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00558d47 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558d48 RET 0x10 */
}
void fn_00558d4b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00558d4b MOV ECX,ESI */
    {   /* 00558d4d CALL 0x607fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x558d52u);
        recomp_call(c, 0x607fd0u);
        if (c->eip != 0x558d52u) return;
    }
    c->eip = 0x558d4du; recomp_jump(c, 0x558d52u); return;
}
void fn_00558d52(X86 *RECOMP_CTX c) {
    {   /* 00558d52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558d53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00558d54 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x1u;  /* 00558d55 MOV EAX,0x1 */
    {   /* 00558d5a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558d5b RET 0x10 */
}
void fn_00558d5e(X86 *RECOMP_CTX c) {
    {   /* 00558d5e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[7];  /* 00558d5f MOV EDX,EDI */
    c->r[1] = c->r[6];  /* 00558d61 MOV ECX,ESI */
    {   /* 00558d63 CALL 0x776d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x558d68u);
        recomp_call(c, 0x776d80u);
        if (c->eip != 0x558d68u) return;
    }
    c->eip = 0x558d63u; recomp_jump(c, 0x558d68u); return;
}
void fn_00558d68(X86 *RECOMP_CTX c) {
    {   /* 00558d68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558d69 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00558d6a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00558d6b AND EAX,0xff */
        uint32_t r_ = (c->r[0] & 0xffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00558d70 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558d71 RET 0x10 */
}
void fn_00558d74(X86 *RECOMP_CTX c) {
    {   /* 00558d74 CMP EBX,0x497 */
        uint32_t a_ = c->r[3], b_ = 0x497u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x558d7au; recomp_jump(c, 0x558dbeu); return; }  /* 00558d7a JNE 0x558dbe */
    c->eip = 0x558d7au; recomp_jump(c, 0x558d7cu); return;
}
void fn_00558d7c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x7e1490u);  /* 00558d7c MOV EDI,dword ptr [0x7e1490] */
    {   /* 00558d82 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d84 PUSH 0xf9 */
        uint32_t v_ = 0xf9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d89 PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d8e PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d93 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d94 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x558d96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x558d96u) return;
    }
    c->eip = 0x558d94u; recomp_jump(c, 0x558d96u); return;
}
void fn_00558d96(X86 *RECOMP_CTX c) {
    {   /* 00558d96 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d9b PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558d9d PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558da2 PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558da7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558da8 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x558daau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x558daau) return;
    }
    c->eip = 0x558da8u; recomp_jump(c, 0x558daau); return;
}
void fn_00558daa(X86 *RECOMP_CTX c) {
    {   /* 00558daa PUSH 0x13b */
        uint32_t v_ = 0x13bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558daf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558db1 PUSH 0x4a6 */
        uint32_t v_ = 0x4a6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558db6 PUSH 0x528 */
        uint32_t v_ = 0x528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558dbb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00558dbc CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x558dbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
        if (c->eip != 0x558dbeu) return;
    }
    c->eip = 0x558dbcu; recomp_jump(c, 0x558dbeu); return;
}
void fn_00558dbe(X86 *RECOMP_CTX c) {
    {   /* 00558dbe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00558dc0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558dc1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00558dc2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00558dc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558dc4 RET 0x10 */
}
void fn_00558dc0(X86 *RECOMP_CTX c) {
    {   /* 00558dc0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00558dc1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00558dc2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00558dc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00558dc4 RET 0x10 */
}