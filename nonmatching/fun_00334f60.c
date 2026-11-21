/* NON-MATCHING best attempt: best 97.6%: dispatcher li a1,1 was reused as arg 1 of FUN_00330010 in case 6 (source passes 1, not 0) -> fixed a1/a3 regs (93.4->97.6); switch on globals directly like sibling 0x3342D0. Left: case 3 only, table base/index regs a1/a2 vs target a2/a3 and sb g_1dde818/sw g_1dde800 scheduled one slot earlier; order 818,800,820 is worse. jtbl rodata 0x404910-0x404930 */
#include "symbols.h"

extern void FUN_0032ff70(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00335250();
extern void FUN_00335420();
extern void FUN_00331760();
extern int FUN_00336520(int a, int b);
extern int FUN_00336af0(unsigned short a, char b);
extern unsigned char g_3d2288[];
extern void FUN_0032fcd0(void);

/* FUN_00334f60 0x334F60, 752 bytes */
void FUN_00334f60(void)
{
    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 7) {
            switch (g_1dde7c8) {
            case 0:
                g_1dde7c8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                FUN_0032ff70(FUN_00335250, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
                g_1dde7c8++;
                break;
            case 6:
                FUN_00330010(FUN_00335250, 1, 6, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818++;
        g_1dde7d0++;
        break;
    case 2:
        g_1dde808 = (signed char)FUN_00336520((signed char)g_1dde808, 6);
        if (FUN_00336af0(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 5)
                g_1dde818 = 4;
            g_1dde810 = 0;
        } else if (FUN_00336af0(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00335420);
            g_1dde818 = 0;
            g_1dde820 = g_3d2288[g_1dde808];
            g_1dde800 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde800 = 5;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
