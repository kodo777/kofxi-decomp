#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void FUN_00209950(void);
extern void FUN_0020a0d0(void);
extern void FUN_003472a0(void);

/* FUN_0020a010 0x20A010, 192 bytes */
void FUN_0020a010(void)
{
    int pad = FUN_001a3420(3, 0, 0) & 0xFFFF;
    if (pad & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (pad & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            FUN_00156350((int)FUN_00209950, (SceneFn)FUN_003472a0);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(FUN_0020a0d0);
        }
    }
}
