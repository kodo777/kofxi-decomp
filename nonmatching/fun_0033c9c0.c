/* NON-MATCHING best attempt: best 93.7%: source case order 0(return),1(break),2,3,4,9 gives the target's reverse compare chain 9,4,3,2,1,0 (87.1->93.7). Left: CW still constant-folds x=192/y=128 in case 3 (target keeps them in s1/s0: li s1,192 in the beql slot) even with x/y fn-scope and shared with case 2's x/y; and the a-regs at entry/switch are one lower than target (ours a0/a1/a2 vs a1/a2/a3), likely the same extra live range. Unused task param made no difference. Untried: local struct pos={192,128}, short/unsigned short x/y, x/y assigned before the switch */
#include "symbols.h"

typedef struct { unsigned short x, y; char d[40]; } SelEnt;
extern SelEnt g_404a00[];
extern char g_404e68[];
extern char g_3d2f90[];
extern char g_3d32fc[], g_3d3398[], g_3d3314[], g_3d3308[];
extern unsigned char g_9e9730;
extern int g_1dde8e0, g_1dde8b0, g_1dde864, g_1dde860;
extern void FUN_00302ae0(char *, int, int);
extern void FUN_00302ba0(char *, int, int, int);
extern void FUN_0033bb40(char *, int);

/* FUN_0033c9c0 0x33C9C0, 720 bytes */
void FUN_0033c9c0(void *task)
{
    int i;
    char *p;
    int x, y;

    p = &g_9e8b10 + g_9e9730 * 1204;

    if (g_9e9738 == 0 || g_9e95c0 == 0) {
        FUN_00155ca0();
        return;
    }
    switch (g_1dde818) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        x = g_404a00[g_1dde8f0].x + 180;
        y = g_404a00[g_1dde8f0].y;
        FUN_003396f0(x, y, g_3d2f90 + (g_1dde8f0 << 5), 0);
        FUN_00339e90(x + 36, y + 18, g_1dde8e8);
        break;
    case 3:
        x = 192;
        y = 128;
        FUN_00302ae0(g_3d32fc, x, y);
        if (g_1dde8b0 != 0) {
            FUN_00302ba0(g_3d3398, 352, x, 160);
        }
        if (g_1dde864 != 0 && (unsigned)g_1dde860 >= 6) {
            FUN_00302ae0(g_3d3314, 384, y + (g_1dde864 << 5));
        } else {
            FUN_00302ae0(g_3d3308, x + (g_1dde860 << 5), y + (g_1dde864 << 5));
        }
        break;
    case 4:
        FUN_0033bb40(p, 1);
        return;
    case 9:
        FUN_00155ca0();
        break;
    }
    {
        SelEnt *e = g_404a00;
        SelEnt *f = g_404a00;
        for (i = 0; i < 9; i++, e++, f++) {
            g_1dde8e0 = g_1dde8f0 != i;
            FUN_003396f0(f->x, f->y, e->d, g_1dde8f0 != i);
        }
    }
    FUN_003396f0(g_404a00[g_1dde8f0].x - 18, g_404a00[g_1dde8f0].y, g_404e68, 0);
    FUN_0033bb40(p, 0);
}
