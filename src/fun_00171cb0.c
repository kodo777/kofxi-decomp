#include "symbols.h"

extern unsigned short g_charTbl[];

/* pad_getButtons 0x171CB0, 144 bytes */
/* desc: Returns the button word of the selected kind from a player's pad record. */
unsigned short pad_getButtons(int a, int b)
{
    unsigned short *p = g_charTbl + a * 279;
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
