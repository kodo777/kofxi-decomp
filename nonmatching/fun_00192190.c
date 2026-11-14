/* NON-MATCHING best attempt: best 98.7%: only diff is 0x60 constant/switch-key register (target li a1,0x60 hoisted before sd ra and key in a2; ours a0/a1). Tried switch case order ascending (needed for descending test chain), case 2/3/default explicit, local c, local k=0x60 as unsigned char/int */
#include "symbols.h"

extern unsigned char g_9bda50;
extern short FUN_0018a250(int x);
extern int FUN_00323b40(int a, int b);

/* FUN_00192190 0x192190, 832 bytes */
void FUN_00192190(char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);

    int k = 0x60;

    switch (p[1]) {
    case 0:
        if ((unsigned)(g_gameMode - 7) < 2) {
            p[1] = k;
            return;
        }
        switch (g_9bda50) {
        case 0:
            if (g_sides[0].b0a == 2 && g_gameMode != 13) {
                p[1] = 0x30;
            } else {
                p[1] = 0x11;
                if (g_settings.playStyle == 0) {
                    if (FUN_0018a250(0) == 0x150) {
                        p[1] = 0x10;
                    }
                } else if (g_sides[0].member[g_sides[0].b28].s08 == 0x70) {
                    p[1] = 0x10;
                }
            }
            break;
        case 1:
            if (g_sides[1].b0a == 2 && g_gameMode != 13) {
                p[1] = 0x30;
            } else {
                p[1] = 0x21;
                if (g_settings.playStyle == 0) {
                    if (FUN_0018a250(1) == 0x150) {
                        p[1] = 0x20;
                    }
                } else if (g_sides[1].member[g_sides[1].b28].s08 == 0x70) {
                    p[1] = 0x20;
                }
            }
            break;
        case 2:
        case 3:
        default:
            p[1] = 0x40;
            break;
        }
        g_1d4d918 |= 0x200;
        break;
    case 0x10:
        FUN_00323890(19, 1, 2);
        p[2] = 19;
        p[1] = 0x50;
        break;
    case 0x11:
        FUN_00323890(16, 1, 2);
        p[2] = 16;
        p[1] = 0x50;
        break;
    case 0x20:
        FUN_00323890(20, 1, 2);
        p[2] = 20;
        p[1] = 0x50;
        break;
    case 0x21:
        FUN_00323890(17, 1, 2);
        p[2] = 17;
        p[1] = 0x50;
        break;
    case 0x30:
        FUN_00323890(18, 1, 2);
        p[2] = 18;
        p[1] = 0x50;
        break;
    case 0x40:
        FUN_00323890(15, 1, 2);
        p[2] = 15;
        p[1] = 0x50;
        break;
    case 0x50:
        if (FUN_00323b40(p[2], 2) != 0) {
            p[1] = 0x60;
        }
        break;
    case 0x60:
        g_1d4d918 |= 0x20;
        FUN_00155ca0();
        break;
    }
}
