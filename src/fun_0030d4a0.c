#include "symbols.h"
void FUN_0030c060(void *a);
void FUN_0030c2a0(void *a);
void FUN_0030c700(void *a);

void stage_updateAnimStopTimers(void);
void FUN_0030ba60(void *a);

/* stage_updateAnims 0x30D4A0, 80 bytes */
/* desc: Runs the stop timers and all the stage animation updaters for one frame. */
void stage_updateAnims(void *a)
{
    stage_updateAnimStopTimers();
    FUN_0030ba60(a);
    FUN_0030c060(a);
    FUN_0030c2a0(a);
    FUN_0030c700(a);
    stage_applyAlphaAnims(a);
}
