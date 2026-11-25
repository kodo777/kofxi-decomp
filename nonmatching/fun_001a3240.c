/* NON-MATCHING best attempt: best 97.4%: parked phase 2 (6 attempts) - dead copies still missing. Tried: switch(g_practice.o0){case 0:..break;case 2:return;} + switch(g_gameMode){case 14..;default..} = 88.3% (compare chain changes); for(;;){...break;} wrapper = 97.4% unchanged; full goto/label form = 97.4% identical (CW normalises); #pragma opt_repositioncode on = 70.1% but length becomes 480 (the 3 dead copies appear) with the gameMode==8 block and practice==0 test moved to the end; inverting the outer/inner if order under that pragma gives identical code (source order ignored). Next: opt_repositioncode on combined with a form that keeps the 8 block inline (e.g. 8-part as fallthrough with goto, or no_branch_likely off/on mix), slti at for n clamp still open */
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
            if (g_sides[(signed char)b].b0a == 2) return;
        }
        if (g_9e9478 & 0xFF000000) {
            if ((signed char)b != g_9e9490) return;
            b = (signed char)g_9e9480;
        }
    }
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
