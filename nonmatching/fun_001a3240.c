/* NON-MATCHING best attempt: best 97.3%: retry2 - still 3 dead branch-likely copies (li 2/li 14/dsll32 t0 after b end) and slti at vs a0/v1 at a>=2 and n>=5. Tried flipped compares (2<=a, 5<=n: no change), reusing short param a for a/4 clamp (90.4%, a stays in a0), int a0 param + short local reused (97.3%, same diffs). Untried: goto/label single-exit layout instead of returns, do{}while(0)+break */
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
            if (g_9bdb5a[(signed char)b * 0x248] == 2) return;
        }
        if (g_9e9478 & 0xFF000000) {
            if ((signed char)b != g_9e9490) return;
            b = (signed char)g_9e9480;
        }
    }
    p = &g_9be8c0[(signed char)b];
    if (g_9cb258[(signed char)b * 9] != 0 && a >= 2) {
        a = a / 4;
        if (a >= 5) a = 4;
        if (p->f12 < g_366408[a]) {
            p->f12 = g_366408[a];
            p->f14 = g_366418[a];
            p->f1C = g_366428[a];
        }
    }
}
