#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern int FUN_00342af0(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343630(void *);
extern void FUN_00343000(void);
extern void FUN_00343580(void *);
extern void FUN_00344290(void);
extern void FUN_00344530(void);
extern void FUN_00351fd0(void);
extern void FUN_003520f0(void);

/* D_3443F0 0x3443F0, 320 bytes */
void D_3443F0(void)
{
    int a;
    g_1de4378 = FUN_00342af0(4, *(unsigned char *)&g_1de4378, FUN_001a3420(2, 2, 0) & 0xFFFF) & 0xFF;
    a = FUN_001a3420(2, 0, 0) & 0xFFFF;
    if (a & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343630(FUN_00344290);
    } else if (a & 0x2000) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x126, 0);
            FUN_00343000();
            FUN_00343580(FUN_00344530);
            break;
        case 1:
            FUN_0014e3f0(0x126, 0);
            FUN_00343630(FUN_00351fd0);
            break;
        case 2:
            FUN_0014e3f0(0x126, 0);
            FUN_00343630(FUN_003520f0);
            break;
        case 3:
            FUN_0014e3f0(0x126, 0);
            FUN_00343630(FUN_00344290);
            break;
        }
    }
}
