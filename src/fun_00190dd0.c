#include "symbols.h"


/* hud_getTimerTiltAmount 0x190DD0, 352 bytes */
/* desc: Returns how far a hit of the given damage level tilts the round timer: reduced for long combos and taken from a second
 * table when the attacker is the leader. */
short hud_getTimerTiltAmount(unsigned id, int v)
{
    signed char a[10] = { 0, 2, 8, 16, 32, 0, 3, 12, 24, 32 };
    signed char b[6] = { 0, 0, -1, 1, -2, 0 };
    unsigned side = (id & 0xc) >> 2;
    signed char w = v;
    unsigned t = (id & 0x30) >> 4;
    int k;

    if (w != 4) {
        k = g_sides[side].b07;
        if (k < 4) id = 0;
        else if (k < 9) id = 1;
        else if (k >= 9) id = 2;
        w = b[id * 2] + w;
        if (w < b[id * 2 + 1]) w = b[id * 2 + 1];
    }
    if (t == g_sides[side].b01)
        return a[w + 5];
    return a[w];
}
