/* NON-MATCHING best attempt: best 99.1% (992 vs 1000 bytes), 89.9% -> 99.1%: ONE cause left, the constant fold in e31e_scrY: target addiu +0x7100 then addiu -0x8000, ours folds both to addiu -0xf00 (2 words wrong + 2 missing, offsets 154/15c and 244/24c); other listed diffs are only branch offsets and a4-a7 vs t0-t3 register names. What fixed the rest: (1) static inline size helper, switch with case 0: return 1 / case 1,2: return 2 / default: return 1 LAST (the emptied default block after case 2 keeps the target's b with li v1,2 in its slot; default first or a dead return after the switch lost it); no default at all = v live over the loop, worse; (2) static inline scrY with a TERNARY on g_9cb280 (if/else puts an aligned label nop at the else head, so beqz+nop; the ternary gives beqzl with the moved sll); (3) int x, y, v order, n++ after the g_1dc0370 += 4, no opt_rebuildconditionals pragma. Fold still there with, inside the ternary: plain ((y-0x8000)*448)/480; (s=y, ((s-0x8000)...)); (s=y, s=((s-0x8000)...)); (s=y, s=s-0x8000, ...). y -= 0x8000 on the parameter stops the argument substitution (133 words). No fold in if/else statement form (s=E; s=f(s); return s). Untried: assignment embedded in both arms as a macro, CONV(s = y*16+0x7100) as in nonmatching/fun_0032e5e0.c; ((s=y)-0x8000); (int)((unsigned)y-0x8000); nested inline sc(y) with statements called in the ternary arm; s = g ? .. : ..; store s after */
#include "symbols.h"
#include "perm.h"
#include "ee_hw.h"

extern void FUN_0010cee0();
extern void FUN_00102810();

typedef struct { float x, y, f; int pad; unsigned char t; } E31e;
typedef struct { E31e *list; float key; } A31e;

static inline int e31e_size(E31e *e)
{
    switch (e->t) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 2;
    default:
        return 1;
    }
}

static inline int e31e_scrY(int y)
{
    /* PERM region: constant fold: target keeps addiu +0x7100 then -0x8000, ours folds to -0xf00 */
    PERM_RANDOMIZE(
    int s;
    return g_9cb280 != 0 ? (s = y, s = s - 0x8000, (s * 448) / 480 + 0x8000) : y;
    )
}

/* FUN_0031e0f0 0x31E0F0, 1008 bytes */
#pragma push
void FUN_0031e0f0(A31e *a)
{
    int i;
    int n = 0;
    E31e *e = a->list;
    float key = a->key;
    g_1dc0370 = (int *)g_700000d0;
    for (i = 0; i < 100; i++, e++) {
        if (e->f == key) {
            int x, y, v;
            int *q;
            v = e31e_size(e);
            x = (int)e->x;
            y = (int)e->y;
            if (v == 2) {
                x -= 1;
                y -= 1;
            }
            q = g_1dc0370;
            *(long long *)q = 0x40034000LL << 32 | 0x8001;
            *(long long *)(q + 2) = 0x5151;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x * 16 + 0x6c00;
            g_1dc0370[1] = e31e_scrY(y * 16 + 0x7100);
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = (x + v) * 16 + 0x6c00;
            g_1dc0370[1] = e31e_scrY((y + v) * 16 + 0x7100);
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            n++;
            if (n >= 20) {
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 20 * 5 + 0x10000000;
                g_70000710 = 0;
                *(int *)&g_70000710 = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100) ;
                n = 0;
            }
        }
    }
    if (n != 0) {
        g_700000c0 = 0;
        *(int *)&g_700000c0 = n * 5 + 0x10000000;
        ((__int128 *)g_700000d0)[n * 5] = 0;
        *(int *)&((__int128 *)g_700000d0)[n * 5] = 0x70000000;
        FUN_0010cee0(0);
        FUN_00102810(g_9be688, &g_700000c0);
        while (EE_HW_R32(D2_CHCR) & 0x100) ;
    }
}
#pragma pop
