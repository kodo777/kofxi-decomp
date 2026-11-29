#include "symbols.h"

/* desc: Script condition comparing the round timer against fixed thresholds. */
int com_checkTimeCond(int a, char *p) {
    int v = g_415c60;
    switch (a) {
    case 0:
        if (v > 50) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 1:
        if (v > 40) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 2:
        if (v > 30) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 3:
        if (v > 20) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    case 4:
        if (v > 10) { *(unsigned short *)(p + 0x234) |= 0x40; return 0; }
        break;
    }
    *(unsigned short *)(p + 0x234) &= 0xffbf;
    return 1;
}
