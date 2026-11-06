/* NON-MATCHING best attempt: best 90.3%: struct-pass retry (6 checks): g_sides[i].i3c/i38/flags0c folded form fixed the case-1 prologue; reading g_challenge.w0c through the g_challenge.step symbol (+0xa) before the ed2 store gave the target load order but CW CSEs the address into a register (addiu %lo(ed2+0xa)) and still emits bnezl+li for the shared return 1 (target bnez with sw edc in the delay slot). Tried if-block vs comma form, f=edc temp, non-volatile ed2 store. Next: a real struct for the 0x1DFBE80 block (one symbol, no pointer CSE) */
#include "symbols.h"
#include "challenge.h"


/* FUN_00355740 0x355740, 368 bytes */
int FUN_00355740(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.step = s + 1;
        break;
    case 1:
        g_sides[g_9e9720].i3c = 0xE0;
        g_sides[g_9e9720].i38 = 0x230;
        if (g_sides[g_9e9720].flags0c & 8) {
            unsigned int f = g_challenge.w0c;
            g_challenge.step = s + 1;
            g_challenge.w0c = f | 0x2000;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        break;
    case 2:
        if (g_challenge.w0c == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    default:
        break;
    }
    return 0;
}
