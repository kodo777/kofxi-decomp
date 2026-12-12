#include "symbols.h"
#include "../include/scene.h"

typedef struct N187ce0 { char pad[0xdc]; unsigned dc; char pad2[0x4a6 - 0xe0]; short s4a6[0x20 / 2 + 3]; char pad3[0x4f0 - 0x4a6 - 0x26]; unsigned char b4f0; } N187ce0;
typedef struct M187ce0 { char pad[0xe]; short h; } M187ce0;

/* actor_regenGuardGauge 0x187CE0, 320 bytes */
/* desc: On a timer, refills member guard gauge up to 0x70, or forces it to -1 for one practice dummy setting. */
void actor_regenGuardGauge(N187ce0 *p)
{
    short *q = p->s4a6;
    M187ce0 *m = (M187ce0 *)&g_sides[(p->dc & 0xc) >> 2].member[(p->dc & 0x30) >> 4];

    if (!(p->b4f0 & 0x80) && !(g_1d4d918 & 0x10100)) {
        if (g_gameMode == 8) {
            if (((p->dc & 0xc) >> 2) != g_9e9748 && g_practice.o4 == 3 && g_practice.o0 == 0 && g_practice.o1 != 0xb) {
                m->h = -1;
                return;
            }
        }
        if (m->h < 0x70) {
            short step = q[18];
            if (--q[16] < 0) {
                q[16] = q[17];
                m->h += step;
                if (m->h > 0x70)
                    m->h = 0x70;
            }
        }
    }
}
