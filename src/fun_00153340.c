#include "symbols.h"

/* FUN_00153340 0x153340, 48 bytes */
char *FUN_00153340(unsigned char idx)
{
    char *base = g_92ef80;
    return base ? base + *(unsigned short *)(base + idx * 2) : 0;
}
