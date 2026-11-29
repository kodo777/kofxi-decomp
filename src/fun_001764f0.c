#include "symbols.h"
extern char FUN_0019c100(void);
extern void result_loadCheckData(int);

/* result_loadWaitLoad 0x1764F0, 80 bytes */
/* desc: task state waiting for a load status of 1 */
void result_loadWaitLoad(int a)
{
    if (FUN_0019c100() == 1) {
        scene_change(result_loadCheckData, a);
    }
}
