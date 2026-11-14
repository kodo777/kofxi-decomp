/* NON-MATCHING best attempt: best 98.5%: only diff is arg to FUN_00357ec0 (target sign-extends dsll32/dsra32 as if param is short; objdiff 100% when symbols.h proto is short, but then callee FUN_00357ec0 (unsigned short) no longer matches). Needs caller-side short proto with callee-side ushort (alias symbol?). Tried fn-ptr cast (jalr, wrong). */
#include "symbols.h"
#include "challenge.h"

extern unsigned char g_9e9730;
extern void FUN_00353c40(int, int);
extern int FUN_00353c00(void);
extern void FUN_00301ae0(int, int);
extern void FUN_003059e0(void *);
extern void FUN_00357f00(void);
extern void FUN_003428a0(void);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void scene_MainMenu_F(void);
extern void FUN_003066e0(void);

/* FUN_00353ce0 0x353CE0, 480 bytes */
void FUN_00353ce0(int a)
{
    g_1dde7e0 += 2;
    if (g_1dde7e0 > 32 && !(g_1dde810 & 8)) {
        int t =g_1dde810 | 8;
        g_1dde7e0 = 32;
        g_1dde810 = t;
        g_9bec78++;
        FUN_00353c40(t, 32);
        slots_releaseAll();
        gfx_setFadeColors(0, 0, 0);
        if ((*(volatile unsigned char *)&g_challenge.b0b) & 1) {
            int s = (*(short *)&g_challenge.h32);
            if (s != 0) {
                FUN_00357ec0(s); /* target needs short param (dsll32/dsra32) but callee 0x357ec0 matches only with unsigned short */
            }
            if (FUN_00353c00() != 0) {
                FUN_00357f00();
                FUN_003428a0();
            }
            FUN_00156380((int)scene_MainMenu_F);
        } else {
            g_9e9738 = 1;
            g_9e9730 = g_9e9720;
            *(int *)&g_1dde8e8 = 1;
            FUN_00301ae0(0, 9);
            FUN_003059e0((void *)FUN_003066e0);
        }
    }
    if (g_1dde7e0 > 32) {
        g_1dde7e0 = 32;
    }
    FUN_00302ea0(0, -16, -2, 640, g_1dde7e0 * 8, 0, 0, 32, 32, 255, 0, 1);
    FUN_00302ea0(0, 464 - g_1dde7e0 * 8, -2, 640, g_1dde7e0 * 8, 0, 0, 32, 32, 255, 0, 1);
}
