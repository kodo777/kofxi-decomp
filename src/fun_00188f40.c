#include "symbols.h"

/* FUN_00188f40 0x188F40, 80 bytes */
int FUN_00188f40(unsigned char *p, short idx)
{
    if (idx == -1) {
        signed char r = ((p[0x8c] & 2) != 0) ^ 1;
        return -r;
    }
    return -((p[0x8c] & 2) != 0);
}
