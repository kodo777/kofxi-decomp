#include "symbols.h"

extern void FUN_00303670(void);

/* FUN_00343330 0x343330, 192 bytes */
void FUN_00343330(void)
{
    FUN_00303670();
    FUN_00154700();
    result_resetState();
    FUN_00175eb0();
    charRes_resetAll();
    task_initPool();
    FUN_00193d60();
    FUN_001738a0();
    fx_initAll8();
    FUN_00163c50();
    slots32_release();
    FUN_001a4330();
    g_9bd9a8 = 0;
    g_3663c0 = -1;
    g_3663c8 = -1;
    gfx_swapQueue();
    FUN_003036c0();
    FUN_003036e0();
    FUN_001a4b00();
    FUN_0032c7d0();
}
