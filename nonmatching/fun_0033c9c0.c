/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

typedef struct { unsigned short x, y; char d[40]; } Ent;
extern Ent g_404a00[];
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
    char *p = &g_9e8b10 + g_9e9730 * 1204;
    int i;

    if (g_9e9738 == 0 || g_9e95c0 == 0) {
        FUN_00155ca0();
        return;
    }
    switch (g_1dde818) {
    case 9:
        FUN_00155ca0();
        break;
    case 4:
        FUN_0033bb40(p, 1);
        return;
    case 3: {
        int a = 192;
        int b = 128;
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
    case 2: {
        int x = g_404a00[g_1dde8f0].x + 180;
        int y = g_404a00[g_1dde8f0].y;
        FUN_003396f0(x, y, g_3d2f90 + (g_1dde8f0 << 5), 0);
        FUN_00339e90(x + 36, y + 18, g_1dde8e8);
        break;
    }
    case 1:
        break;
    case 0:
        return;
    default:
        break;
    }
    for (i = 0; i < 9; i++) {
        g_1dde8e0 = g_1dde8f0 != i;
        FUN_003396f0(g_404a00[i].x, g_404a00[i].y, g_404a00[i].d, g_1dde8f0 != i);
    }
    FUN_003396f0(g_404a00[g_1dde8f0].x - 18, g_404a00[g_1dde8f0].y, g_404e68, 0);
    FUN_0033bb40(p, 0);
}
