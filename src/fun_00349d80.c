#include "symbols.h"

extern int g_1dfbe80;
extern int g_1dfbe88;
extern unsigned short g_1dfbe96;
extern char *g_3d4060;
extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_0034a710(int, char *);
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void (*)(void));
extern void task_setOrCreate(void (*)(void), int);
extern void FUN_00343700(void (*)(void), void (*)(void));
extern void FUN_00349d20(void);
extern void FUN_00349ef0(void);
extern void FUN_00349f60(void);
extern void FUN_00347a30(void);
extern void D_343FF0(void);
extern void FUN_0034a090(void);

void FUN_00349d80(void)
{
    int s1;
    int s0 = FUN_001a3420(3, 0, 0) & 0xFFFF;
    if (s0 & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s0 & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 == 0) {
            switch (g_1dfbe88) {
            case 1:
                s1 = FUN_0034a710(0, g_3d4060 + 0x220);
                break;
            case 2:
                s1 = FUN_0034a710(1, g_3d4060 + 0x220);
                break;
            }
            if (s1 == -1) {
                FUN_002099d0(FUN_00349f60);
                FUN_00349f60();
            } else {
                FUN_001a48c0(0x45);
                task_setOrCreate(D_343FF0, 1);
                FUN_002099d0(FUN_00349ef0);
            }
        } else {
            FUN_00343700(FUN_00349d20, FUN_0034a090);
            g_1dfbe80 = g_1dfbe96;
            FUN_002099d0(FUN_00347a30);
        }
    }
}
