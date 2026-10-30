#include "symbols.h"

/* FUN_0032a850 0x32A850, 48 bytes */
int FUN_0032a850(char *obj, unsigned short v)
{
    if (v != 0xffff) {
        *(short *)(obj + 0x88) = v;
    } else {
        *(unsigned char *)(obj + 0x274) |= 4;
    }
    return 1;
}
