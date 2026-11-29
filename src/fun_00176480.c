#include "symbols.h"

extern int FUN_00176da0(int);
extern void result_taskCheckData(int);

/* result_taskCheckLoad 0x176480, 112 bytes */
void result_taskCheckLoad(int a)
{
    int id = *(volatile unsigned char *)(*(int *)(a + 16) + 188);
    if (FUN_00176da0((short)id) != 0) {
        FUN_0019b970();
        scene_change(result_taskWaitLoad, a);
        return;
    }
    scene_change(result_taskCheckData, a);
}
