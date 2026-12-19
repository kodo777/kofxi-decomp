#include "symbols.h"
#include "port.h"

/* gfx_registerImageStub 0x19F750, 16 bytes */
/* desc: Empty stub given an image file name and its header block before the palette format and upload calls; gfx_loadFixFont
 * returns its result. */
int gfx_registerImageStub(char *a, char *b)
{
    /* port: returns the caller's v0; gfx_loadFixFont passes it on and its only caller, scene_Id06, discards it.
     * The other caller (0x329960) discards it too. */
    PORT_RETURN(0)
}
