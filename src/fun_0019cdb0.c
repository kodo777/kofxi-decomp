#include "symbols.h"

/* FUN_0019cdb0 0x19CDB0, 80 bytes */
void FUN_0019cdb0(char *p, unsigned int idx)
{
    char *q = (char *)((idx & 0xffff) * 8) + (int)p;
    short *e = (short *)(q + 262);
    if (*e % 8 == 0) {
        *(short *)(p + 1192) = *(short *)(p + 1192) + 1;
    }
    *e = *e + 1;
}
