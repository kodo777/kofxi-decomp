#include "symbols.h"

extern unsigned char g_415cf0;
extern void FUN_002099d0(void (*fn)(void));

/* gfx_progressiveRevert 0x3008A0, 64 bytes */
/* desc: Once the prompt is idle, restores interlaced output and asks about progressive scan again. */
void gfx_progressiveRevert(void)
{
    if (g_415cf0 == 0) {
        gfx_setInterlaceMode();
        FUN_002099d0(gfx_progressiveAskStart);
    }
}
