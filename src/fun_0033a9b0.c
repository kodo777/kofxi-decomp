#include "symbols.h"
#include "actor.h"
#include "scene.h"
#include "practice.h"

extern int actor_getSide(int);

/* FUN_0033a9b0 0x33A9B0, 240 bytes */
unsigned char FUN_0033a9b0(Actor *a, unsigned char *p, unsigned char v)
{
    if (g_gameMode != 8)
        return v;
    if (g_practice.o0 != 2 && g_practice.o1 != 11 && g_practice.o3 == 1
        && g_sides[actor_getSide(a->id) & 0xff].b07 == 0) {
        if (v > 4) {
            v = 6;
            p[1] = 6;
        } else {
            v = 4;
            p[1] = 4;
        }
    }
    return v;
}
