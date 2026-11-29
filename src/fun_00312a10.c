#include "symbols.h"

/* gfx_setSpriteSlotPalette 0x312A10, 32 bytes */
/* desc: Stores a per-slot value, set from palette data addresses, that the type 0x700 sprite draw entry later reads. */
void gfx_setSpriteSlotPalette(int idx, int val)
{
    g_1da4380[idx] = val;
}
