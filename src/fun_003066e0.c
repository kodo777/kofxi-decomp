#include "symbols.h"

extern int g_9bda40;
extern unsigned char g_9e9730;
extern short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00336a10(int, int);
extern void FUN_003059e0(void *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00339f20(int, int, int);
extern char FUN_00354360[];
extern char D_4035A8[];
extern char scene_MainMenu_B[];
#define G_SEL (*(volatile int *)&g_1dde8e8)

/* FUN_003066e0 0x3066E0, 336 bytes */
void FUN_003066e0(void)
{
    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (FUN_001a3420(g_9e9730, 0, 0) & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = (G_SEL != 0) ^ 1;
    } else if (FUN_00336a10(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (G_SEL == 1) {
            FUN_003059e0(FUN_00354360);
        } else {
            FUN_003059e0(scene_MainMenu_B);
        }
    }
    FUN_00302ea0(-96, -96, -2, 768, 576, 0, 0, 32, 32, 255, 0, 1);
    FUN_003397f0(320, 164, D_4035A8, 0);
    FUN_00339f20(320, 200, G_SEL);
}
