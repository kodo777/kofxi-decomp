#include "symbols.h"
extern char FUN_0019c100(void);
extern void result_taskCheckData(int);

/* result_taskWaitLoad 0x1764F0, 80 bytes */
void result_taskWaitLoad(int a)
{
    if (FUN_0019c100() == 1) {
        scene_change(result_taskCheckData, a);
    }
}
