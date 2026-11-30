#include "symbols.h"

/* gfx_loadResidentImages 0x303670, 48 bytes */
/* desc: loads the resident image file into VRAM and returns -1 if that reports failure */
int gfx_loadResidentImages(void)
{
    return -(gfx_loadResidentImagesCall() < 0);
}
