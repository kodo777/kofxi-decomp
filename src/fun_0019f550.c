#include "symbols.h"
#include "port.h"

/* gfx_pollTextureLoadStub 0x19F550, 16 bytes */
/* desc: Empty stub polled by the image upload step while waiting for completion. */
int gfx_pollTextureLoadStub(void *p)
{
    /* the PS2 returns whatever v0 holds: at FUN_0019c130's first poll the elapsed ms just compared (0..13), then 1 (the
       loop test), so the wait ends after at most two polls; the port reports the upload done */
    PORT_RETURN(1)
}
