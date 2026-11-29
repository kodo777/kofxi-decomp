#include "symbols.h"

/* obj_scriptOpClearWork26c 0x32BA20, 32 bytes */
/* desc: Script opcode that clears the four script work halfwords at offsets 0x26c to 0x272. */
int obj_scriptOpClearWork26c(void *a0, short *a1)
{
    a1[0x136] = 0;
    a1[0x137] = 0;
    a1[0x138] = 0;
    a1[0x139] = 0;
    return 0;
}
