#include "symbols.h"
#include "actor.h"
#include "scene.h"
#include "practice.h"

extern int actor_getSide(int);

/* practice_overrideActivationLevel 0x33A9B0, 240 bytes */
/* desc: In practice mode, under an option setting, forces the picked activation value to 4 or 6. */
unsigned char practice_overrideActivationLevel(Actor *a, unsigned char *p, unsigned char v)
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
