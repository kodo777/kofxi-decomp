#include "symbols.h"

/* gfx_loadResidentImagesCall 0x19B760, 48 bytes */
/* desc: Thin wrapper that calls the resident image loader and returns its result. */
int gfx_loadResidentImagesCall(void)
{
    register int x;
    gfx_uploadResidentImages();
    return x;
}
