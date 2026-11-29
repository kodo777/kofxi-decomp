#include "symbols.h"

extern void scene_resetSystems(void);

/* FUN_0015dbf0 0x15DBF0, 64 bytes */
void FUN_0015dbf0(int *p)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    FUN_0015e550();
    scene_gotoNext(p);
}
