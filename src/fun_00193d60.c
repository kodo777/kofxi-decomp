#include "symbols.h"

/* FUN_00193d60 0x193D60, 128 bytes */
void FUN_00193d60(void)
{
    unsigned short i;
    int *p;

    i = 0;
    do {
        p = (int *)((char *)g_9bd1a0 + i * 8);
        i += 8;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0;
        p[9] = 0;
        p[10] = 0;
        p[11] = 0;
        p[12] = 0;
        p[13] = 0;
        p[14] = 0;
        p[15] = 0;
    } while (i < 64);
    g_9bd198 = 0;
}
