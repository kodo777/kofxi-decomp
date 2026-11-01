/* NON-MATCHING best attempt: best 94.7%: 4 bytes over; operand load/register order in g_9bea22/g_9bea26 or-chains (case b==2/3, lui order) and an extra andi before final and-with-c; tried int param, a as accumulator, if-chains vs switch, operand swaps, ushort casts */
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
            r = (unsigned short)((unsigned short)(g_9bea22 | (unsigned short)(g_9bea26 & 0xF0)) | g_9bea2e) | (unsigned short)(g_9bea32 & 0xF0);
        } else {
            r = (unsigned short)((unsigned short)(g_9bea22 | g_9bea26) | g_9bea2e) | g_9bea32;
        }
    } else {
        if (b == 0) {
            r = E(g_9bea22, a);
        } else if (b == 1) {
            r = E(g_9bea20, a);
        } else if (b == 2) {
            r = E(g_9bea22, a) | (unsigned short)(E(g_9bea26, a) & 0xF0);
        } else {
            r = E(g_9bea22, a) | E(g_9bea26, a);
        }
    }
    if (c != 0) {
        r = r & c;
    }
    return r;
}
