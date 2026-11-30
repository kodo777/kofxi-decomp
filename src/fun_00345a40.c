#include "symbols.h"
extern int FUN_001a80e8(void);
extern void FUN_001a8108(int *);
extern void net_loadMessageFile(int);
extern char D_343FF0[];
extern void net_netcnfPromptInit(void);

/* net_netcnfDeleteWaitLoop 0x345A40, 160 bytes */
/* desc: Waits for the config delete request to finish and shows the success or failure message. */
void net_netcnfDeleteWaitLoop(void)
{
    int v[196];

    if (FUN_001a80e8() == 0) {
        FUN_001a8108(v);
        if (v[0] < 0) {
            net_loadMessageFile(0x33);
            task_setOrCreate(D_343FF0, 1);
            scene_setCurrentAndNext((int)net_netcnfConfirmWaitLoop, (SceneFn)net_netcnfPromptInit);
        } else {
            net_loadMessageFile(0x34);
            task_setOrCreate(D_343FF0, 1);
            scene_setCurrentAndNext((int)net_netcnfConfirmTimedWaitInit, (SceneFn)net_netcnfPromptInit);
        }
    }
}
