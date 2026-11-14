/* NON-MATCHING best attempt: best 87.1%: switch order 2,3,4,9 and two-pointer loop match structurally; CW constant-folds a=192/b=128 (target keeps them in s1/s0 across calls, shifting s2/s3 allocation) and p/mult regs start a1/a2 vs ours a0/a1; tried register, fn-scope a/b, local order */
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
void FUN_0033c9c0(void)
{
    int i;
    char *p;

    p = &g_9e8b10 + g_9e9730 * 1204;

    if (g_9e9738 == 0 || g_9e95c0 == 0) {
        FUN_00155ca0();
        return;
    }
    switch (g_1dde818) {
    case 2: {
        int x = g_404a00[g_1dde8f0].x + 180;
        int y = g_404a00[g_1dde8f0].y;
        FUN_003396f0(x, y, g_3d2f90 + (g_1dde8f0 << 5), 0);
        FUN_00339e90(x + 36, y + 18, g_1dde8e8);
        break;
    }
    case 3: {
        int a, b;
        a = 192;
        b = 128;
        FUN_00302ae0(g_3d32fc, a, b);
        if (g_1dde8b0 != 0) {
            FUN_00302ba0(g_3d3398, 352, a, 160);
        }
        if (g_1dde864 != 0 && (unsigned)g_1dde860 >= 6) {
            FUN_00302ae0(g_3d3314, 384, b + (g_1dde864 << 5));
        } else {
            FUN_00302ae0(g_3d3308, a + (g_1dde860 << 5), b + (g_1dde864 << 5));
        }
        break;
    }
    case 4:
        FUN_0033bb40(p, 1);
        return;
    case 9:
        FUN_00155ca0();
    case 1:
        break;
    case 0:
        return;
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
