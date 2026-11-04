#include "symbols.h"

extern void FUN_002fe0d0(int, void (*)(void));
extern void FUN_002099d0(void (*)(void));
extern void FUN_002ff230(void);
extern void FUN_002ff470(void);

/* FUN_002ff3d0 0x2FF3D0, 160 bytes */
void FUN_002ff3d0(void)
{
    int v;

    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v < -10) {
        FUN_002fe0d0(17, FUN_002ff230);
        return;
    }
    if (v <= 0) {
        FUN_002fe0d0(15, FUN_002ff230);
        return;
    }
    FUN_002099d0(FUN_002ff470);
}
