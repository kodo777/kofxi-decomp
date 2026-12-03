#include "symbols.h"

/* bullet_cmdEnableAutoFacing 0x144300, 48 bytes */
/* desc: Script command that on the first frame sets bit 0x40 at +0x438, which makes the object update its turn request and facing. */
int bullet_cmdEnableAutoFacing(void *a, unsigned char *p)
{
    if (p[0x438] & 2) {
        p[0x438] |= 0x40;
    }
    return 0;
}
