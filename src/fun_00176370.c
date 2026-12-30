#include "symbols.h"

/* result_loadCheckData 0x176370, 128 bytes */
/* desc: state of the result_createTask chain; ends the task if no data is loaded */
void result_loadCheckData(int *arg)
{
    int s0 = arg[4];
    result_resetLoadState();
    result_loadDemoFile((char *)s0);
    if (result_isDataLoaded() == 0) {
        g_9ba220 = 1;
        *(int *)g_9ba240 = 0;
        task_destroy(arg);
        return;
    }
    scene_change((SceneFn)result_loadSetupData,(int)arg);
}
