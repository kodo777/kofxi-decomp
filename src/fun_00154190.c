#include "symbols.h"

/* stage_ModelDrawTask 0x154190, 48 bytes */
/* desc: Requests the stage draw every frame for model-data stages unless the stage is paused. */
void stage_ModelDrawTask(void)
{
    if (!(g_92f348 & 2)) {
        stage_requestDraw();
    }
}
