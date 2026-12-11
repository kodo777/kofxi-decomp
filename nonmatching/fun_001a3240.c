/* NON-MATCHING best attempt: best 97.4%: phase 2026-12-11 (6 attempts), rule part broken: rule 2 copy case - the 3 dead heads (li a0,2 at +0x6c, li a0,14 at +0x80, dsll32 t0,a1,24 at +0xa0, all else-heads of if/else whose then-part ends in return/goto) need >=2 predecessors at slot-fill time but have one visible pred in the target's own layout, so the 2nd pred is an edge removed after slot filling (not a layout one). Tried this phase: switch(practice){case 0;case 2:return} alone = 90.0% (beqz chain); switch(gameMode) 8/14/default = 88.7% (cases sorted 14 first); (pr==0&&b!=g)||pr==2 = 94.3% (li a0,2 copy APPEARS but b==g path falls into X instead of beql to L15: confirms the count rule); opt_repositioncode on = 67.7% (8 block moved to end again, Y copy appears); no-else ifs ending in goto apply/goto check = 97.4% identical (unreachable fallthrough does not count); ternary pr==0?b!=g:pr==2 = 94.2% (xor/sltu materialised). n>4 instead of n>=5 gives slti at (right) but moves n to v1 (7 more reg diffs). t0 vs a4 for (signed char)b is register-only, maybe stack residue (ubprobe.py not in agent tools). Next: an inlined static helper returning a bool for each level (join threading), or the flag form ok=0/ok=1 + if(ok) */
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
