/* NON-MATCHING best attempt: best 86.4%: ours caches the repeated scene-fn address (FUN_003303d0) in s0 (frame 0x20 vs 0x10); fn-ptr lui scheduled before arg setup in case 1; case 2 g_1dde818=3 store scheduled earlier than target. Tried data-array vs func decl, literal addresses (ori, worse), !=0^1 form, alias symbols (breaks link). */
#include "symbols.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(int a, int b, signed char c, int d, int e, int f);
extern void FUN_00330010(int a, int b, signed char c, int d, int e, int f);
extern int  FUN_00336520(int a, int b);
extern int  FUN_00336af0(int a, int b);
extern int  FUN_002fd160(int a);
extern void FUN_0030d680(void);
extern void FUN_002ff690();
extern char FUN_003303d0[];
extern char FUN_00331ae0[];extern int g_3d1850[];
extern unsigned char g_3d1e78[];

/* FUN_00331760 0x331760, 896 bytes */
void FUN_00331760(void)
{
    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            if (g_1dde7c8 < 7) {
                FUN_0032ff70((int)FUN_00331ae0, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 160, 32);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
            if (g_1dde7c8 == 7) {
                FUN_00330010((int)FUN_00331ae0, 1, g_1dde7c8, 640, 400, 480);
                g_1dde7c8 = g_1dde7c8 + 1;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        g_1dde7d0 = g_1dde7d0 + 1;
        break;
    case 2:
        g_1dde800 = (signed char)FUN_00336520((signed char)g_1dde800, 8);
        g_1dde808 = g_1dde800;
        if (FUN_00336af0(0x2000, 3)) {
            g_1dde818 = 3;
            g_9e9480 = ((g_9bea22 & 0x2000) != 0) ^ 1;
            if (g_1dde808 == 7) {
                g_1dde818 = 4;
            }
            g_1dde810 = 0;
        } else if (FUN_00336af0(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        if (g_1dde7d0 < 85) {
            g_1dde7d0 = g_1dde7d0 + 1;
            if (g_1dde7d0 == 85) {
                FUN_0030d680();
            }
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380(g_3d1850[g_1dde808]);
            g_1dde818 = 0;
            g_1dde800 = 0;
            g_1dde820 = g_3d1e78[g_1dde808];
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_003303d0);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 5;
            g_1dde7f8 = 1;
            if (FUN_002fd160(5)) {
                FUN_00156350((int)FUN_002ff690, (SceneFn)FUN_003303d0);
            } else {
                FUN_00156380((int)FUN_003303d0);
            }
        }
        break;
    }
}
