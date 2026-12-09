#include "symbols.h"

extern void gfx_setDrawFlagsStub(int);

/* result_loadTask 0x1763F0, 64 bytes */
/* desc: first state of the task made by result_createTask */
void result_loadTask(int a)
{
    gfx_setDrawFlagsStub(0);
    scene_change(result_loadCheckLoad, a);
}
