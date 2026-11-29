#include "symbols.h"

/* stage_requestDraw 0x30D4F0, 16 bytes */
/* desc: Sets the flag that makes the main loop's stage routine update and draw the stage this frame. */
void stage_requestDraw(void)
{
    g_1d11df0 = 1;
}
