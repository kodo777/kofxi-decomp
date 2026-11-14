/* NON-MATCHING best attempt: best 93.4%: structure matches, but a1 vs a3 register for the switch-case local i (target keeps li a1,1 in dispatcher; ours uses v1), tail g_1dde808 temp a3 vs a1, store scheduling in case 3; tried local i (block/function scope), int-typed args instead of short, store reorder, unsigned char state local, switch+jump table rodata 0x404910-0x404930 */
#include "symbols.h"

extern void FUN_0032ff70(int a0, int a1, char a2, int a3, int a4, int a5);
extern void FUN_00330010(int a0, int a1, char a2, int a3, int a4, int a5);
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
    int i;
    unsigned char st = g_1dde818;
    switch (st) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 7) {
            i = g_1dde7c8;
            switch (i) {
            case 0:
                g_1dde7c8 = i + 1;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                FUN_0032ff70((int)FUN_00335250, 0, i, -288, i * 32 + 192, 32);
                g_1dde7c8++;
                break;
            case 6:
                FUN_00330010((int)FUN_00335250, 0, 6, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818++;
        g_1dde7d0++;
        break;
    case 2:
        g_1dde808 = (char)FUN_00336520((char)g_1dde808, 6);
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
