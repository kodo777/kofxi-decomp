#include "symbols.h"

/* net_stageDrawTask 0x3433F0, 48 bytes */
/* desc: Task installed by many network screens that requests the stage draw each frame and calls FUN_0020a3a0. */
void net_stageDrawTask(void)
{
    stage_requestDraw();
    FUN_0020a3a0();
}
