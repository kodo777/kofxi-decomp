#include "symbols.h"

/* fun_001a45a0 0x1A45A0, 112 bytes */
/* desc: Prepares two GS image load packets when the menu memory layout is set up. */
void gfx_initMenuLoadImages(void)
{
    FUN_0020a460();
    FUN_001014c8(g_1c0a210, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1c0a090, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
}
