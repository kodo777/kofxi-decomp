/* NON-MATCHING best attempt: best 99.4%: code matches (fix: copy signed char param into local w declared between side and t). Only diff is the local-array templates @7/@9: they must be this unit's .data at 0x364D98-0x364DB0, but fn.py start --rodata requires 16-aligned ranges and 0x364D90-0x364D97 belongs to the previous function's table (refs D_00364D94). Needs fn.py to allow 8-aligned .data ranges, then start --rodata 0x364d98 0x364db0. */
#include "symbols.h"

extern unsigned char g_9bdb51[]; /* 0x9BDB51 = g_sides+1, 0x248 stride */

/* FUN_00190dd0 0x190DD0, 352 bytes */
signed char FUN_00190dd0(unsigned id, signed char v)
{
    signed char a[10] = { 0, 2, 8, 16, 32, 0, 3, 12, 24, 32 };
    signed char b[6] = { 0, 0, -1, 1, -2, 0 };
    unsigned side = (id & 0xc) >> 2;
    signed char w = v;
    unsigned t = (id & 0x30) >> 4;
    int k;

    if (w != 4) {
        k = g_9bdb57[side * 0x248];
        if (k < 4) id = 0;
        else if (k < 9) id = 1;
        else if (k >= 9) id = 2;
        w = b[id * 2] + w;
        if (w < b[id * 2 + 1]) w = b[id * 2 + 1];
    }
    if (t == g_9bdb51[side * 0x248])
        return a[w + 5];
    return a[w];
}
