/* NON-MATCHING best attempt: best 79.8%: GS quad-packet writer (3 args, sibling of 0x20b020/0x20b3f0); ours 984 vs 1004 bytes, target hoists a0*16+27648 into s0 and x/w<<8+8 early, regalloc uses t-regs vs our a4-a7; tried unsigned shift, hoisted locals (no change) */
#include "symbols.h"

#define P g_1c0a480
#define Q64(o) (*(long long *)(P + (o)))
#define W(o) (*(int *)(P + (o)))

/* FUN_0020c760 0x20C760, 1008 bytes */
void FUN_0020c760(int a0, int a1, int a2)
{
    int v = (unsigned short)a2;
    int x, w, y, hx, hw;
    int ox = a0 * 16 + 27648;
    long long f;
    if (v < 272) {
        x = v % 16;
        w = ((unsigned)v >> 4) + 4;
    } else if (v < 288) {
        x = v % 16;
        w = 31;
    } else {
        x = v % 16;
        w = 21;
    }
    hx = x * 256 + 8;
    hw = w * 256 + 8;
    Q64(0) = 4LL | (0x10000000LL << 32);
    Q64(8) = 14;
    Q64(16) = 0;
    Q64(24) = 63;
    Q64(32) = 0x61313480LL | (0x2007D006LL << 32);
    Q64(40) = 6;
    f = g_9cb280 != 0;
    Q64(48) = (f << 5) | (f << 6);
    Q64(56) = 20;
    Q64(64) = 5;
    Q64(72) = 8;
    Q64(80) = 0x8001LL | (0x60AB4000LL << 32);
    Q64(88) = 0x413413;
    P += 96;
    W(0) = hx;
    W(4) = hw;
    W(8) = 0;
    W(12) = 0;
    P += 16;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    P += 16;
    W(0) = ox;
    if (g_9cb280 != 0) {
        int t = a1 * 16 + 28928 - 32768;
        y = (t * 448 / 480 + 32767 + 1) & ~15;
    } else {
        y = a1 * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    P += 16;
    W(0) = (x * 16 + 16) * 16;
    W(4) = (w * 16 + 16) * 16;
    W(8) = 0;
    W(12) = 0;
    P += 16;
    W(0) = 128;
    W(4) = 128;
    W(8) = 128;
    W(12) = 128;
    P += 16;
    W(0) = (a0 + 16) * 16 + 27648;
    if (g_9cb280 != 0) {
        int t = (a1 + 16) * 16 + 28928 - 32768;
        y = (t * 448 / 480 + 32767 + 1) & ~15;
    } else {
        y = (a1 + 16) * 16 + 28928;
    }
    W(4) = y;
    W(8) = -1;
    W(12) = 0;
    P += 16;
}
