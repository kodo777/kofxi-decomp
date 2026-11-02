#include "symbols.h"

extern void FUN_0020df80(void *a, void *b);

/* fun_0020e310 0x20E310, 96 bytes */
void FUN_0020e310(char *a, char *b)
{
    unsigned short *p = (unsigned short *)b;
    while (*p != 0xFFFF) {
        FUN_0020df80(a, p);
        p += 8;
    }
}
