#include "symbols.h"

/* obj_scriptRequest 0x32A850, 48 bytes */
/* desc: Requests a switch to another script, or sets a flag when given 0xffff. */
int obj_scriptRequest(char *obj, unsigned short v)
{
    if (v != 0xffff) {
        *(short *)(obj + 0x88) = v;
    } else {
        *(unsigned char *)(obj + 0x274) |= 4;
    }
    return 1;
}
