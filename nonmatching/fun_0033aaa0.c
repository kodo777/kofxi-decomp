/* NON-MATCHING best attempt: best 90.5%: unsigned char v + uchar return (caller's prototype) fixes daddiu a1,0,6 (89.0->90.5). Remaining: layout. Early 'if (mode!=8) return v;' gives target's beq/nop/b+move for the first test, but a following 'if (o0==2) return v;' gets bne/nop/b and o1 gets the beql; '||' merge gives bnel. Untried: mode early-return then o0 as a switch/one-case form, or nested if (o0!=2) { if (...) v=6; } after the early return */
#include "symbols.h"

/* FUN_0033aaa0 0x33AAA0, 160 bytes */
unsigned char FUN_0033aaa0(unsigned *p, unsigned char v)
{
    if (g_gameMode != 8) {
    } else if (g_practice.o0 != 2 && g_practice.o1 != 11 && g_practice.o3 == 1 && g_sides[(p[55] & 0xc) >> 2].b07 == 0) {
        v = 6;
    }
    return v;
}
