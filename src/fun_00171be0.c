#include "symbols.h"

extern unsigned char D_9B48C0[];        /* 0x9B48C0, 0x22E-byte records */

/* FUN_00171be0 0x171BE0, 208 bytes */
unsigned int FUN_00171be0(int a, unsigned int b)
{
    unsigned short *p;

    if (g_gameMode == 8) {
        int c = g_9e9748;
        if (a != c) {
            if (!(g_415bf8 & (1 << c))) return 0;
            a ^= 1;
        }
    }
    p = (unsigned short *)(D_9B48C0 + a * 0x22e);
    switch (b) {
    case 0: return p[1];
    case 1: return p[2];
    case 2: return p[3];
    case 3: return p[4];
    case 4: return p[0];
    case 7: return p[5];
    case 8: return p[6];
    }
    return 0;
}
