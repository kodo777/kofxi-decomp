#include "symbols.h"

extern char s_403618[];
extern int g_9bda40;
extern unsigned char g_9bda50;
extern unsigned char g_9b4820;
extern short g_9bda68;
extern unsigned char g_9bdb10;
extern void FUN_0012f960(void);
extern void FUN_0017db00(int);
extern void FUN_003112f0(void);
extern int FUN_0018a1c0(void);
extern int FUN_0018a520(unsigned char);
extern void FUN_0019b8c0(int a, int b, double c, int d, char *e);
extern void FUN_00310510(int *p);
extern void FUN_00310630(int);
extern void FUN_00342770(void);
extern void FUN_0019d1a0(void);
extern void FUN_0019d250(void);
extern void FUN_0030e8c0(int);
extern void FUN_0030e8d0(int);
extern void FUN_00310dd0(int);

/* FUN_003106e0 0x3106E0, 1776 bytes */
void FUN_003106e0(int arg0)
{
    int i;
    int n;
    int s0;
    unsigned char *p;
    unsigned char r;
    unsigned char t;

    FUN_0012f960();
    FUN_0017db00(arg0);
    if (g_gameMode != 7) {
        FUN_003112f0();
    }
    n = g_9bda40 - 1;
    g_9bda40 = n;
    if (!(g_9b4820 & 1) && n > 0) {
        return;
    }
    gfx_setFadeColors(0, 0, 0);
    p = (unsigned char *)g_sides;
    for (i = 0; i < 4; i++) {
        unsigned char c;
        *(int *)(p + 0x4c) = *(int *)(p + 0x44);
        if ((g_9bdb10 & 3) != 3) {
            *(int *)(p + 0x244) += g_9bda68;
            *(signed char *)(p + 0x242) += 1;
        }
        c = p[5];
        if (c != FUN_0018a520(i)) {
            *(signed char *)(p + 0x242) = 0;
        }
        p += 0x248;
    }
    if (g_gameMode == 8) {
        FUN_0019b800(-1);
        FUN_0019b8c0(14, 14, 15.5, 12, s_403618);
        scene_change(FUN_0030e8c0, arg0);
        return;
    }
    if (g_settings.playStyle != 0) {
        if (g_settings.playStyle == 2) {
            switch (g_9bda50) {
            case 0:
                FUN_00310510((int *)&g_sides[0]);
                break;
            case 1:
                FUN_00310510((int *)&g_sides[1]);
                break;
            }
            for (i = 0; i < 2; i++) {
                if (g_sides[i].b06 == 0) {
                    g_sides[i].member[g_sides[i].b03].s08 = -1;
                }
            }
            s0 = 0;
            for (i = 0; i < 2; i++) {
                if (FUN_0018a520(i) == 0) {
                    s0 += i + 1;
                }
            }
            switch (s0) {
            case 0:
                g_9bda00 += 1;
                scene_change(FUN_0030e8d0, arg0);
                return;
            case 1:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 1;
                g_9bda50 = 1;
                break;
            case 2:
                g_sides[0].b06 = 1;
                g_sides[1].b06 = 0;
                g_9bda50 = 0;
                break;
            case 3:
                if (g_9bda00 != -1) {
                    g_sides[0].member[g_sides[0].b03].s08 = 0;
                    g_sides[1].member[g_sides[1].b03].s08 = 0;
                    g_9bda00 = -1;
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        } else if (g_settings.playStyle == 1) {
            switch (g_9bda50) {
            case 0:
                g_sides[0].b2c += 1;
                FUN_00310510((int *)&g_sides[0]);
                break;
            case 1:
                g_sides[1].b2c += 1;
                FUN_00310510((int *)&g_sides[1]);
                break;
            case 2:
            case 3:
                g_sides[0].b2c += 1;
                g_sides[1].b2c += 1;
                break;
            }
            s0 = 0;
            for (i = 0; i < 2; i++) {
                if (g_settings.opt4 < g_sides[i].b2c) {
                    s0 += i + 1;
                }
            }
            if (s0 == 3) {
                if (g_sides[0].b2c > g_sides[1].b2c) {
                    s0 = 1;
                }
                if (g_sides[1].b2c > g_sides[0].b2c) {
                    s0 = 2;
                }
            }
            switch (s0) {
            case 0:
                g_9bda00 += 1;
                scene_change(FUN_0030e8d0, arg0);
                return;
            case 1:
                g_sides[0].b06 = 1;
                g_sides[1].b06 = 0;
                g_9bda50 = 0;
                break;
            case 2:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 1;
                g_9bda50 = 1;
                break;
            case 3:
                if (g_9bda00 != -1) {
                    g_9bda00 = -1;
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        } else {
            r = FUN_0018a1c0();
            t = r;
            switch (g_9bda50) {
            case 0:
                if (t & 1) {
                    g_sides[0].b06 = 1;
                    g_sides[1].b06 = 0;
                    g_9bda50 = 0;
                } else {
                    FUN_00342770();
                    FUN_00310630(1);
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                break;
            case 1:
                if (t & 2) {
                    g_sides[0].b06 = 0;
                    g_sides[1].b06 = 1;
                    g_9bda50 = 1;
                } else {
                    FUN_00342770();
                    FUN_00310630(0);
                    scene_change(FUN_0030e8d0, arg0);
                    return;
                }
                break;
            case 2:
            case 3:
                g_sides[0].b06 = 0;
                g_sides[1].b06 = 0;
                g_9bda50 = 3;
                break;
            }
        }
    }
    n = FUN_0018a1c0() & 0xff;
    if (n != 0) {
        t = n;
        if ((t & 1) && g_sides[1].b06 != 0) {
            FUN_00310630(0);
        }
        if ((t & 2) && g_sides[0].b06 != 0) {
            FUN_00310630(1);
        }
        FUN_0019d1a0();
    }
    FUN_0019d250();
    scene_change(FUN_00310dd0, arg0);
}
