/* NON-MATCHING best attempt: best 99.9%: only one branch differs; inner-else 'b' in case 9 goes to end directly (ours 0x294) vs target's double jump via 0x346ec8. Tried nested else, switch (worse), early return, int arg, *(int*)&g_1dfbe90 for sw zero */
#include "symbols.h"

extern void FUN_00300f30(void);
extern void FUN_00346f10(void);
extern void FUN_003431d0(void);
extern void FUN_001a4910(void);
extern void task_setOrCreate(void *fn, int a);
extern void FUN_0010f948(char *s, int a);
extern void FUN_00224050(void *p);
extern void FUN_0021eda0(void);
extern void FUN_002eccb0(void);
extern int FUN_003430a0(void);
extern int FUN_0020f2a8(void *p);
extern char g_4051a0[];
extern char g_1de00e0[];
extern char g_1de1158[];
extern char g_1de21d0[];
extern char g_1de3248[];
extern char g_1ddff88[];
extern int g_3d4420;
extern int g_3d40a0;
extern int g_1ddead0;
extern int g_9e9598;
extern unsigned int g_9e9590;
extern void FUN_003433f0(void);
extern void FUN_003461c0(int);
extern void FUN_00346610(int);
extern void FUN_00347010(int);
extern void FUN_003468a0(int);
extern void FUN_00346c20(int);

/* FUN_00346c60 0x346C60, 688 bytes */
void FUN_00346c60(int arg)
{
    g_9e9478 = 1;
    FUN_00154700();
    g_1dfbdc8 = 0;
    FUN_00300f30();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    FUN_00346f10();
    slots_releaseAll();
    slots_resetGlobals();
    FUN_001a4610(0);
    FUN_003431d0();
    FUN_001a4910();
    g_9bd9c0 = 0;
    task_setOrCreate(FUN_003433f0, 0);
    FUN_0010f948(g_4051a0, arg);
    if (arg == 0) {
        FUN_00224050(g_1de00e0);
        FUN_00224050(g_1de1158);
        FUN_00224050(g_1de21d0);
        FUN_00224050(g_1de3248);
        *(int *)&g_1dfbe90 = 0;
        FUN_00156350((int)FUN_00346c20, FUN_003461c0);
    } else if (arg == 1) {
        FUN_00224050(g_1de00e0);
        FUN_00224050(g_1de1158);
        FUN_00224050(g_1de21d0);
        FUN_00224050(g_1de3248);
        *(int *)&g_1dfbe90 = 0;
        FUN_00156350((int)FUN_00346c20, FUN_003461c0);
    } else if (arg == 9) {
        FUN_0021eda0();
        FUN_002eccb0();
        g_1dfbe90 = arg;
        if (FUN_003430a0() == 0) {
            if (g_9e9598 != 0) {
                g_9e9598 -= 1;
            }
            if (g_9e9590 < 10) {
                g_9e9590 += 1;
            }
            FUN_00156350((int)FUN_00346c20, FUN_003468a0);
            return;
        }
        if (FUN_0020f2a8(g_1ddff88) > 0) {
            g_1ddeab8 = (int)g_1ddff88;
            g_1ddead0 = (int)&g_3d4420;
            g_3d40a0 = (int)g_1de21d0;
            FUN_00156350((int)FUN_00347010, FUN_003468a0);
        } else {
            FUN_00156350((int)FUN_00346c20, FUN_003468a0);
        }
    } else {
        FUN_0021eda0();
        g_1dfbe90 = arg;
        FUN_00156350((int)FUN_00346c20, FUN_00346610);
    }
}
