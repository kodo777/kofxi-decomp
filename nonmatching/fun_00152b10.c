/* NON-MATCHING best attempt: best 75.0%: branch layout (if g_92f340<9 call else consts) matches; needs g_92f100/g_92f102 volatile (reloads) but then tail scheduling differs: target loads w(t1)/h(a3) with all luis hoisted, srl not sra, y=0 local with sign-extended +0x20; tried unsigned int/short locals, load order, chained assignment */
#include "symbols.h"

/* FUN_00152b10 0x152B10, 336 bytes */
int FUN_00152b10(void)
{
    unsigned int w, h;
    short y;
    if (g_92f340 < 9) {
        unsigned short *p = (unsigned short *)FUN_00152ae0(2);
        g_92f100 = p[0];
        g_92f102 = p[1];
    } else {
        g_92f100 = 0x600;
        g_92f102 = 0x2C0;
    }
    if (g_92f100 <= 0) {
        g_92f100 = 0x5F6;
    }
    if (g_92f102 <= 0) {
        g_92f102 = 0x2C0;
    }
    w = g_92f100;
    g_92f108 = g_92f104 = w >> 1;
    h = g_92f102;
    g_92f106 = h >> 1;
    g_92f110 = 0;
    g_92f10a = h - 0xF0;
    g_92f10e = h;
    g_92f10c = 0;
    y = 0;
    g_92f118 = y;
    g_92f11a = (short)h - 0x20;
    g_92f112 = w;
    g_92f11c = y + 0x20;
    g_92f11e = (short)w - 0x20;
    return 0;
}
