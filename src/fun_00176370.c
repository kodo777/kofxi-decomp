#include "symbols.h"

extern void FUN_00176430(int *);

/* FUN_00176370 0x176370, 128 bytes */
void FUN_00176370(int *arg)
{
    int s0 = arg[4];
    FUN_00177f30();
    FUN_00176db0((char *)s0);
    if (FUN_001770c0() == 0) {
        g_9ba220 = 1;
        *(int *)g_9ba240 = 0;
        FUN_00155ca0(arg, 1);
        return;
    }
    scene_change((SceneFn)FUN_00176430,(int)arg);
}
