/* NON-MATCHING best attempt: best 90.8%: structure and sizes match (344 bytes); only register allocation differs (target keeps signed-char v in a1 extended in place between the 0xc and 0x30 masks, ours copies to a3 and shifts k/side regs). Tried int/unsigned id, nested vs chain if, int v0 param copy, local k decl */
#include "symbols.h"

extern unsigned char g_9bdb51[]; /* 0x9BDB51 = g_sides+1, 0x248 stride */

/* FUN_00190dd0 0x190DD0, 352 bytes */
signed char FUN_00190dd0(unsigned id, signed char v)
{
    signed char a[10] = { 0, 2, 8, 16, 32, 0, 3, 12, 24, 32 };
    signed char b[6] = { 0, 0, -1, 1, -2, 0 };
    unsigned side = (id & 0xc) >> 2;
    unsigned t;
    int k;

    t = (id & 0x30) >> 4;
    if (v != 4) {
        k = g_9bdb57[side * 0x248];
        if (k < 4) id = 0;
        else if (k < 9) id = 1;
        else if (k >= 9) id = 2;
        v = b[id * 2] + v;
        if (v < b[id * 2 + 1]) v = b[id * 2 + 1];
    }
    if (t == g_9bdb51[side * 0x248])
        return a[v + 5];
    return a[v];
}
