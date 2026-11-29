#include "symbols.h"

/* gfx_resetDrawTextureCache 0x31E550, 64 bytes */
/* desc: Clears the remembered texture and palette upload state used by the draw-queue callbacks. */
void gfx_resetDrawTextureCache(void)
{
    g_1da47a0 = 0;
    g_1da479c = 0;
    g_1da4798 = 0;
    g_1da4794 = 0;
    g_1da4790 = 0;
    g_1da4780 = 0;
}
