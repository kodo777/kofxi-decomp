#include "symbols.h"
#include "challenge.h"
#include "scene.h"


#define TAIL() \
    if (m->s08 == 0x70) { \
        *(short *)(o + 0x4a6) = 0; \
    } else if (m->s08 < 0x70 && other->b07 <= 0) { \
        if (*(short *)(o + 0x4a6) <= 0) { \
            m->s08 = 0x70; \
            *(short *)((char *)m + 0xa) = 0x70; \
            *(short *)(o + 0x4a8) = 0x70; \
            *(short *)(o + 0x4b0) = 0x70; \
        } else { \
            *(short *)(o + 0x4a6) = *(short *)(o + 0x4a6) - 1; \
        } \
    }

/* actor_refillPracticeHealth 0x1873F0, 688 bytes */
/* desc: In practice and some challenge conditions, refills the point member's health to 0x70 after a delay. */
void actor_refillPracticeHealth(char *o)
{
    unsigned int v;
    unsigned int side, idx;
    Side *me;
    Side *other;
    SideMember *m;

    if (g_gameMode != 8 && g_gameMode != 7) {
        return;
    }
    if (!(*(unsigned char *)(o + 0x4f0) & 0x80)) {
        v = *(unsigned int *)(o + 0xdc);
        side = (v & 0xc) >> 2;
        idx = (v & 0x30) >> 4;
        me = &g_sides[side];
        other = &g_sides[side ^ 1];
        m = &me->member[idx];
        if (me->b03 == idx && !(g_1d4d918 & 0x10100)) {
            if (g_gameMode == 8 && g_practice.o5 == 0) {
                TAIL()
            } else if (g_gameMode == 8 && g_9e95c0 == 9) {
                TAIL()
            } else if (g_gameMode == 7 && (g_challenge.flags & 0x40) && side == (g_9e9720 ^ 1)) {
                TAIL()
            } else if (g_gameMode == 7 && (g_challenge.flags & 0x80000) && side == g_9e9720) {
                TAIL()
            }
        }
    }
}
