#include "symbols.h"

extern void *FUN_00127120(void *p, int v, int n);

/* gfx_copyPaletteColors 0x19F680, 16 bytes */
/* desc: Copies n 16-bit colour entries (n * 2 bytes) for the palette loaders. */
void *gfx_copyPaletteColors(void *p, int v, int n)
{
    return FUN_00127120(p, v, n * 2);
}
