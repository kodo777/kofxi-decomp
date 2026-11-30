#include "symbols.h"

extern unsigned char D_9B48C0[];        /* 0x9B48C0, 0x22E-byte records */

/* pad_getSlotInputPracticeSwap 0x171BE0, 208 bytes */
/* desc: Returns the requested input word of a player's slot, flipping the side index in practice mode when the mask allows. */
unsigned int pad_getSlotInputPracticeSwap(int a, unsigned int b)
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
