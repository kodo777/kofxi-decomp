#include "symbols.h"

extern struct { unsigned v : 24; unsigned pad : 8; } D_364120[];

/* side_getCharaFlagIndex 0x18B5F0, 464 bytes */
/* desc: Returns the bit index of the table flag belonging to the side's current character, used when starting the battle BGM. */
unsigned char side_getCharaFlagIndex(int s)
{
    unsigned char *p;
    unsigned v;
    unsigned char idx;
    unsigned char r;

    if (g_settings.playStyle == 0) {
        p = (unsigned char *)((char *)&g_sides[0].member[0].m01 + s * 0x248);
        idx = p[(g_sides[s].b01 & 0xf) << 5];
    } else {
        idx = g_sides[s].member[0].m01;
    }
    v = D_364120[idx].v;
    if (v == 0x1) r = 0;
    else if (v == 0x2) r = 1;
    else if (v == 0x4) r = 2;
    else if (v == 0x8) r = 3;
    else if (v == 0x10) r = 4;
    else if (v == 0x20) r = 5;
    else if (v == 0x40) r = 6;
    else if (v == 0x80) r = 7;
    else if (v == 0x100) r = 8;
    else if (v == 0x200) r = 9;
    else if (v == 0x400) r = 10;
    else if (v == 0x400) r = 10;
    else if (v == 0x800) r = 11;
    else if (v == 0x1000) r = 12;
    else if (v == 0x2000) r = 13;
    else if (v == 0x4000) r = 14;
    else if (v == 0x8000) r = 15;
    else if (v == 0x10000) r = 16;
    else if (v == 0x20000) r = 17;
    return r;
}
