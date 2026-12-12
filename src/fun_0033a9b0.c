#include "symbols.h"
#include "actor.h"
#include "scene.h"
#include "practice.h"

extern int actor_getOpponentSide(int);

/* practice_forceCounterHitType 0x33A9B0, 240 bytes */
/* desc: In practice mode with COUNTER: ON, forces the hit-record type to 4 (or 6 above 4) while the opponent side's combo counter is 0 (Mad Gear RE: a real counter hit of a type-1 record is type 3). */
unsigned char practice_forceCounterHitType(Actor *a, unsigned char *p, unsigned char v)
{
    if (g_gameMode != 8)
        return v;
    if (g_practice.o0 != 2 && g_practice.o1 != 11 && g_practice.o3 == 1
        && g_sides[actor_getOpponentSide(a->id) & 0xff].b07 == 0) {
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
