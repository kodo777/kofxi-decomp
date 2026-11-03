/* NON-MATCHING best attempt: best 99.2%: only slti dest at (target) vs v0 (ours); switch cases 0..4 with local int v=g_415c60 hoisted; tried if-chain, u16 v, r-flag, inverted break form (all worse) */
#include "symbols.h"

int FUN_0013f360(int a, char *p) {
    int v = g_415c60;
    switch (a) {
    case 0:
        if (v >= 51) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 1:
        if (v >= 41) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 2:
        if (v >= 31) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 3:
        if (v >= 21) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 4:
        if (v >= 11) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    }
    *(unsigned short *)(p + 0x234) &= 0xffbf;
    return 1;
}
