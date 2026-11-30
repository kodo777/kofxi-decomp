#include "symbols.h"

/* gfx_isTexUploadDone 0x3036A0, 32 bytes */
/* desc: Returns true when g_3663c0 is -1, which loaders poll after issuing the stubbed upload request. */
int gfx_isTexUploadDone(void)
{
    return g_3663c0 == -1;
}
