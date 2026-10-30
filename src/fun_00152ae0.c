#include "symbols.h"

/* FUN_00152ae0 0x152AE0, 48 bytes */
char *FUN_00152ae0(unsigned char idx)
{
    char *base = g_92ef88;
    if (base != 0) {
        return base + *(unsigned short *)(base + idx * 2);
    }
    return 0;
}
