/* NON-MATCHING best attempt: best 99.4%: only diff r &= c emits andi a2 before and (target and; andi after). Tried c unsigned int/long long (same), (unsigned short)(r & c) and ((int)r & c) casts (extra andi), int r + ushort casts on chains (worse), return c ? r & c : r (98.8%). Next: permuter, or c copied into a ushort/int local before the test */
#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned short g_9bea26, g_9bea32;

#define U(x) ((unsigned short)(x))
#define E(base, i) (*(unsigned short *)((char *)&(base) + (i) * 12))

/* pad_readButtons 0x1A3420, 720 bytes
 * Best 99.4%: only diff is `r &= c` emitting andi v1,a2,0xffff before the and
 * (target: and v0,v0,a2; andi v0,v0,0xffff).
 * Tried (parked tier, 2026-11-19): c unsigned int / long long (99.4%, same);
 * r = (unsigned short)(r & c) and ((int)r & c) (99.4%, extra andi instead);
 * int r with U() casts on the or-chains (worse, chain scheduling and return
 * andi change); return c ? r & c : r (98.8%). */
unsigned short pad_readButtons(int a, int b, int c)
{
    unsigned short r;

    if (g_gameMode == 14) {
        a = g_9e9480;
    }
    if (g_9e9478 & 0xFF000000) {
        a = g_9e9480;
    }
    if (a == 3) {
        if (g_9e9478 != 0) {
            a = g_9e9480;
        } else {
            a = 0;
            if (g_9bdb10 & 1) a += 1;
            if (g_9bdb10 & 2) a += 2;
            if (a == 0) return 0;
            a = a - 1;
        }
    } else if (a == 4) {
        if (g_9e9478 != 0) {
            a = (g_9e9480 != 0) ^ 1;
        } else {
            a = 0;
            if (!(g_9bdb10 & 1)) a += 1;
            if (!(g_9bdb10 & 2)) a += 2;
            if (a == 0) return 0;
            a = a - 1;
        }
    } else if (a == 5) {
        a = g_9e9720;
    }
    if (a == 2) {
        if (b == 0) {
            r = g_9bea22 | g_9bea2e;
        } else if (b == 1) {
            r = g_9bea20 | g_9bea2c;
        } else if (b == 2) {
            r = g_9bea22;
            r |= g_9bea26 & 0xF0;
            r |= g_9bea2e;
            r |= g_9bea32 & 0xF0;
        } else {
            r = g_9bea22;
            r |= g_9bea26;
            r |= g_9bea2e;
            r |= g_9bea32;
        }
    } else {
        if (b == 0) {
            r = E(g_9bea22, a);
        } else if (b == 1) {
            r = E(g_9bea20, a);
        } else if (b == 2) {
            r = E(g_9bea22, a);
            r |= E(g_9bea26, a) & 0xF0;
        } else {
            r = E(g_9bea22, a);
            r |= E(g_9bea26, a);
        }
    }
    if (c != 0) {
        r &= c;
    }
    return r;
}
