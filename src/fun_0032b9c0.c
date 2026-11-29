#include "symbols.h"

/* obj_scriptOpToggleFlipX 0x32B9C0, 32 bytes */
/* desc: Script opcode that toggles the object's horizontal mirror flag. */
int obj_scriptOpToggleFlipX(void *a0, unsigned char *a1)
{
    a1[0x78] ^= 2;
    return 0;
}
