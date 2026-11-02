#include "symbols.h"

extern void FUN_001370b0(void);
extern void FUN_00155dc0(int);
extern void FUN_0013afc0(int);

/* FUN_001395b0 0x1395B0, 112 bytes */
void FUN_001395b0(int arg)
{
    g_9bd9d0 = 0xFF;
    FUN_00155940();
    FUN_001370b0();
    if (g_9ba208 & 0x100000) {
        scene_change(FUN_0013afc0, arg);
    } else {
        FUN_00155dc0(arg);
    }
}
