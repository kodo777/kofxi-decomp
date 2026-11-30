#include "symbols.h"

/* scene_Id06Loop 0x1A0760, 48 bytes */
/* desc: per-frame state of scene 6 that draws the COIN ERROR message */
void scene_Id06Loop(void)
{
    gfx_setStringColor(-1);
    gfx_queuePrintfFormatted(15, 16, s_3df370);
}
