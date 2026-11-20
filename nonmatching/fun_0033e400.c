/* NON-MATCHING best attempt: best 97.5%: case 3 only (p=g_3d37a0 first, i, ea78,ea60,818, p+=i, ea68, 820=*p); target luis ea68/820 early in own regs (a0/a2) so p/i get t0/t1. parked-tier tried (all worse): ea78=808 then index p[g_1ddea78]/g_3d37a0[g_1ddea78] (95.8), 820=p[i] before ea68, store order ea78,ea68,820,ea60,818, i before p, chained g_1ddea68=g_1dde818=0 (adds andi). CW does reorder loads above stores (lbu hoisted above sb 818 when not split by p+=i). */
#include "symbols.h"

extern void FUN_0032fcd0();
extern void FUN_00340fb0(void);
extern void FUN_00301ae0(int, int);
extern void FUN_0030d680(void);
extern void FUN_0030d630(int);
extern void FUN_0033e790(void);
extern void FUN_003303d0(void);
extern int FUN_00336520(int, int);
extern int FUN_00336af0(unsigned short, char);
extern void FUN_0032ff70(int, char, char, short, int, int);
extern int g_3d3790[];
extern unsigned char g_3d37a0[];

/* FUN_0033e400 0x33E400, 912 bytes */
void FUN_0033e400(void)
{
    int i;
    unsigned char *p;
    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = 0;
        g_1dde7f8 = 0;
        FUN_00340fb0();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 4) {
            switch (g_1dde7c8) {
            case 0:
            case 1:
            case 2:
                FUN_0032ff70((int)FUN_0033e790, 0, g_1dde7c8, -0x120, g_1dde7c8 * 32 + 0xc0, 32);
                g_1dde7c8++;
                break;
            case 3:
                FUN_0032ff70((int)FUN_0033e790, 1, 3, 0x280, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
        }
        if (g_1dde7d0 < 0x55) {
            if (++g_1dde7d0 == 0x55) {
                FUN_0030d680();
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        if (g_1dde7d0 < 0x55) {
            if (++g_1dde7d0 == 0x55) {
                FUN_0030d680();
            }
        }
        g_1dde808 = g_1dde800 = (signed char)FUN_00336520((signed char)g_1dde800, 4);
        if (FUN_00336af0(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 3) {
                g_1dde818 = 4;
            } else {
                FUN_00301ae0(g_1dde808, 12);
            }
            g_1dde810 = 0;
        } else if (FUN_00336af0(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380(g_3d3790[g_1dde808]);
            p = g_3d37a0;
            i = g_1dde808;
            g_1ddea78 = i;
            g_1ddea60 = 1;
            g_1dde818 = 0;
            p += i;
            g_1ddea68 = 0;
            g_1dde820 = *p;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_003303d0);
            g_1dde820 = 0;
            g_1dde800 = 4;
            g_1dde7f8 = 1;
            g_1dde818 = 9;
            FUN_0030d630(1);
        }
        break;
    }
}
