#include "symbols.h"

extern int g_3d64a0[];
extern int FUN_001a3420();
extern int FUN_00342af0(int, unsigned char, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern void FUN_00343700(int, SceneFn);
extern void FUN_003487c0(void);
extern void FUN_00348d80(void);
extern void FUN_00349160(void);
extern void FUN_00349200(void);
extern void FUN_002fec10(void);
extern void FUN_002ff1f0(void);

/* FUN_00348df0 0x348DF0, 880 bytes */
void FUN_00348df0(void)
{
    int s0 = FUN_001a3420(3, 2, 0) & 0xffff;
    if (g_1dfbea9 != 0) {
        g_1de4378 = (unsigned char)FUN_00342af0(7, g_1de4378, s0);
    } else {
        g_1de4378 = g_3d64a0[(unsigned char)FUN_00342af0(7, g_1de4378, s0)];
    }
    s0 = (unsigned short)s0;
    if (s0 & 0x20) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea9 = (g_1dfbea9 == 2) ? 0 : g_1dfbea9 + 1;
            break;
        case 1:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea8 = (g_1dfbea8 == 4) ? 0 : g_1dfbea8 + 1;
            break;
        case 2:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeaa = (g_1dfbeaa == 2) ? 0 : g_1dfbeaa + 1;
            break;
        case 3:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeab = (g_1dfbeab == 3) ? 0 : g_1dfbeab + 1;
            break;
        }
    } else if (s0 & 0x80) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea9 = (g_1dfbea9 == 0) ? 2 : g_1dfbea9 - 1;
            break;
        case 1:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea8 = (g_1dfbea8 == 0) ? 4 : g_1dfbea8 - 1;
            break;
        case 2:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeaa = (g_1dfbeaa == 0) ? 2 : g_1dfbeaa - 1;
            break;
        case 3:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeab = (g_1dfbeab == 0) ? 3 : g_1dfbeab - 1;
            break;
        }
    }
    if (s0 & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        FUN_00343580((void *)FUN_003487c0);
    } else if (s0 & 0x2000) {
        switch (g_1de4378) {
        case 4:
            FUN_0014e3f0(0x126, 0);
            FUN_00343580((void *)FUN_00349200);
            break;
        case 5:
            FUN_0014e3f0(0x126, 0);
            g_gameMode = 15;
            FUN_00343700((int)FUN_002fec10, (SceneFn)FUN_00348d80);
            FUN_00343580((void *)FUN_00349160);
            break;
        case 6:
            FUN_0014e3f0(0x126, 0);
            g_gameMode = 15;
            FUN_00343700((int)FUN_002ff1f0, (SceneFn)FUN_00348d80);
            FUN_00343580((void *)FUN_00349160);
            break;
        }
    }
}
