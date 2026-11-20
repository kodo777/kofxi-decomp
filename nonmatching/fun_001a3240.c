/* NON-MATCHING best attempt: best 97.4%: retry3 - 'a > 1' instead of 'a >= 2' fixed slti at (MATCHING-TIPS 243). Remaining: 3 dead branch-likely copies (li 2 / li 14 / dsll32 t0 after b end) and slti v1 vs at for the n clamp. 'n > 4' (own short n or reused a) gives slti at but moves n to v1 (95.0%); 'n >= 5' keeps n in a0 but slti v1. do{}while(0) around the gameMode block: no change (CW drops it). 'practice==0 && b!=x' return then 'practice==2' return: 95.0%, no threading. Untried: switch(g_gameMode)/switch(g_practice.o0) with returns, goto into shared tail, n clamp as ternary or declared at top */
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
void FUN_001a3240(int a0, int b)
{
    short a;
    E9be8c0b *p;

    a = a0;

    if (a < 0) return;
    if ((g_sceneId & 0xFF00) == 0x100) return;
    do {
    if (g_gameMode == 8) {
        if (g_practice.o0 == 0) {
            if ((signed char)b != g_9e9748) return;
        } else if (g_practice.o0 == 2) {
            return;
        }
    } else {
        if (g_gameMode == 14) {
            if (b != 0) return;
            b = (signed char)g_9e9480;
        } else {
            if (g_sides[(signed char)b].b0a == 2) return;
        }
        if (g_9e9478 & 0xFF000000) {
            if ((signed char)b != g_9e9490) return;
            b = (signed char)g_9e9480;
        }
    }
    } while (0);
    p = &g_9be8c0[(signed char)b];
    if (g_9cb258[(signed char)b * 9] != 0 && a > 1) {
        short n = a / 4;
        if (n >= 5) n = 4;
        if (p->f12 < g_366408[n]) {
            p->f12 = g_366408[n];
            p->f14 = g_366418[n];
            p->f1C = g_366428[n];
        }
    }
}
