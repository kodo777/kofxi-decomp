#include "symbols.h"

extern short g_3637f0;
extern short g_9ba7d0;
extern unsigned char g_9bac60[];
extern int g_9ba380[];

/* result_getNextReadIndex 0x177350, 208 bytes */
/* desc: Returns the next resource index waiting to be read, or -1. */
long result_getNextReadIndex(void)
{
    short cur = g_3637f0;
    int idx;

    if (g_9ba7d0 < cur) {
        return -1;
    }
    idx = g_9ba7b0[cur * 2];
    if (idx == -1) {
        return -1;
    }
    if (g_9bac60[idx] & 0x40) {
        g_3637f0 = cur + 1;
        return -1;
    }
    if (g_9ba380[idx] != 0 || g_9ba580[idx] != 0) {
        return -1;
    }
    return (short)idx;
}
