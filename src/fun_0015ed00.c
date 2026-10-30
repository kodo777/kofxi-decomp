#include "symbols.h"

/* FUN_0015ed00 0x15ED00, 32 bytes */
unsigned short FUN_0015ed00(unsigned short **pp)
{
    unsigned short *p = *pp;
    *pp = p + 1;
    return *p;
}
