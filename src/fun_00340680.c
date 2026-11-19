#include "symbols.h"

extern int FUN_00341640(int);
extern void FUN_00302ae0(char *, int, int);
extern unsigned short D_3D3834[][6];

static inline void drawC(char *p, int k, int x, int y)
{
    x -= (unsigned)D_3D3834[k][0] >> 1;
    FUN_00302ae0(p + k * 12, x, y);
}

/* FUN_00340680 0x340680, 496 bytes */
void FUN_00340680(int a, int b, int i)
{
    char *p = g_3d3830;

    if (g_1ddea78 == 0) {
        if (i + g_1ddea64 * 18 < 40) {
            if (FUN_00341640(i)) {
                FUN_00302ae0(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
            } else {
                FUN_00302ae0(p + 144, a, b);
            }
        }
    } else if (g_1ddea78 == 1) {
        if (i + g_1ddea64 * 18 < 36) {
            FUN_00302ae0(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
        }
    } else if (i + g_1ddea64 * 9 < 34) {
        int o, k;
        if (FUN_00341640(i)) {
            FUN_00302ae0(p + (i + 92) * 12, a, b);
        } else {
            FUN_00302ae0(p + 1092, a, b);
        }
        drawC(p, i + (g_1ddea64 * 9 + 102), a + 64, b + 56);
    }
}
