#include "symbols.h"

extern int FUN_00176da0(int);
extern void result_loadCheckData(int);

/* result_loadCheckLoad 0x176480, 112 bytes */
/* desc: task state choosing between a load wait and the data check */
void result_loadCheckLoad(int a)
{
    int id = *(volatile unsigned char *)(*(int *)(a + 16) + 188);
    if (FUN_00176da0((short)id) != 0) {
        file_createMesFontLoadTask();
        scene_change(result_loadWaitLoad, a);
        return;
    }
    scene_change(result_loadCheckData, a);
}
