/* NON-MATCHING best attempt: best 97.3%: target has 3 orphan/dead blocks (li 2 / li 14 after unconditional b, extra dsll32 t0) from jump threading; ours 468 vs 480 bytes. Tried else-if chain, goto L15 layout, nested vs && form (worse 94.9%), int b param with signed char casts */
#include "symbols.h"

typedef struct {
    char pad0[0x12];
    short f12;
    short f14;
    char pad16[6];
    short f1C;
    char pad1E[0x82];
} E9be8c0b;

extern E9be8c0b g_9be8c0[];

/* FUN_001a3240 0x1A3240, 480 bytes */
void FUN_001a3240(short a, int b)
{
    short n;
    E9be8c0b *p;

    if (a < 0) return;
    if ((g_sceneId & 0xFF00) == 0x100) return;
    if (g_gameMode == 8) {
        if (g_9cb240 == 0) {
            if ((signed char)b != g_9e9748) return;
        } else if (g_9cb240 == 2) {
            return;
        }
    } else {
        if (g_gameMode == 14) {
            if (b != 0) return;
            b = (signed char)g_9e9480;
        } else {
            if (g_9bdb5a[(signed char)b * 0x248] == 2) return;
        }
        if (g_9e9478 & 0xFF000000) {
            if ((signed char)b != g_9e9490) return;
            b = (signed char)g_9e9480;
        }
    }
    p = &g_9be8c0[(signed char)b];
    if (g_9cb258[(signed char)b * 9] != 0 && a >= 2) {
        n = a / 4;
        if (n >= 5) n = 4;
        if (p->f12 < g_366408[n]) {
            p->f12 = g_366408[n];
            p->f14 = g_366418[n];
            p->f1C = g_366428[n];
        }
    }
}
