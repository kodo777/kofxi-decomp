#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344380(void);
extern void FUN_00344990(int);
extern void FUN_00300f90(int);

/* FUN_003448d0 0x3448D0, 192 bytes */
void FUN_003448d0(void)
{
    int s = FUN_001a3420(3, 0, 0) & 0xFFFF;
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            FUN_00156350((int)FUN_00300f90, FUN_00344990);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(FUN_00344380);
        }
    }
}
