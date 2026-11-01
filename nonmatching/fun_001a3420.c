/* NON-MATCHING best attempt: best 99.4%: or-chains fixed with accumulator form (r = x; r |= y & 0xF0; ...). Only diff: r &= c (int c) emits andi v1,a2,0xffff before and (target: and v0,v0,a2; andi). Tried: return r & c (98.9%), unsigned short c (andi before beqz instead, 99.4%). Next: r as int local / (unsigned short)(r & c) cast / c as unsigned int */
#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned short g_9bea26, g_9bea32;

#define E(base, i) (*(unsigned short *)((char *)&(base) + (i) * 12))

/* FUN_001a3420 0x1A3420, 720 bytes */
unsigned short FUN_001a3420(int a, int b, int c)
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
