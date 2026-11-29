#include "symbols.h"

extern int actor_getAttackParam(int, int, int);

/* actor_getComboDamageScale 0x18C120, 208 bytes */
/* desc: Returns a damage scale that drops as the side's hit count reaches 3 or more, for attacks marked as scalable. */
float actor_getComboDamageScale(unsigned int a, int b, int c)
{
    unsigned int i = (a & 0xc) >> 2;
    unsigned char v = g_sides[i].b07;
    float r;
    if (v < 3) {
        r = 1.0f;
    } else if ((unsigned char)actor_getAttackParam(b, c, 1) != 0) {
        int t = (int)((unsigned)v >> 1) * 5 + 25;
        r = (float)(100 - t) / 100.0f;
    } else {
        r = 1.0f;
    }
    return r;
}
