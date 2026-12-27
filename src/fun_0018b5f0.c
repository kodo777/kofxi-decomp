#include "symbols.h"
#include "port.h"

extern struct { unsigned v : 24; unsigned pad : 8; } D_364120[];

/* side_getCharaFlagIndex 0x18B5F0, 464 bytes */
/* desc: Returns the bit index of the table flag belonging to the side's current character, used when starting the battle BGM. */
unsigned char side_getCharaFlagIndex(int s)
{
    unsigned char *p;
    unsigned v;
    unsigned char idx;
    /* a table value that is none of the 18 bits (D_364120 entries 40-47 hold 0x3) leaves r unset. The PS2 returns the
       v0 its only caller left (scene_GamePlayStartBgm, 0x311194): the result of side_getCharaId(s) just before, i.e.
       g_sides[s].b04 (18, 19 or 20 there). */
    unsigned char r PORT_UNINIT(g_sides[s].b04);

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
