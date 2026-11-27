/* NON-MATCHING best attempt: best 97.0%: 'if (mode!=8) return v;' then 'switch (o0) { case 2: return v; }' (one-case switch) gives target's beql for o0 (90.5->97.0). Only diff left: o1==11 test is beql v0,v1,ret / move v0,a1 (threaded to the jr) where target has beq to the shared move + nop. Tried same 97.0%: o1 as 'if (o1==11) {} else if (...)', o1 as switch {case 11: break; default: ...}. Untried: per-function '#pragma opt_repositioncode on' or 'no_branch_likely' only around... (needs function-wide; would also lose o0's beql), o1 test as its own one-case switch with 'return v' moved after, permuter (2 words) */
#include "symbols.h"

/* FUN_0033aaa0 0x33AAA0, 160 bytes */
unsigned char FUN_0033aaa0(unsigned *p, unsigned char v)
{
    if (g_gameMode != 8) {
        return v;
    }
    switch (g_practice.o0) {
    case 2:
        return v;
    }
    if (g_practice.o1 != 11 && g_practice.o3 == 1 && g_sides[(p[55] & 0xc) >> 2].b07 == 0) {
        v = 6;
    }
    return v;
}
