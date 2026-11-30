#include "symbols.h"

extern short g_9ba7d0;
extern unsigned char g_9bac60[];
extern char g_9babe0[];
extern char g_9bacf0[];
extern int g_9baf70[][3];

/* result_getNextVtransIndex 0x177BA0, 288 bytes */
/* desc: Returns the next resource index ready for transfer, or -1. */
long result_getNextVtransIndex(void)
{
    int cur = g_3637f8;
    int idx;

    if (g_9ba7d0 < cur) {
        return -1;
    }
    idx = g_9ba7b0[cur * 2 + 1];
    if (idx == -1) {
        return -1;
    }
    if (g_9bac60[idx] & 0x20) {
        g_3637f8 = cur + 1;
        return -1;
    }
    if (g_9ba580[idx] == 0) {
        if (g_9babe0[idx] != 0) {
            g_3637f8 = cur + 1;
        }
        return -1;
    }
    if (g_9bacf0[idx] != 0) {
        return -1;
    }
    if (g_9baf70[idx][0] != 0) {
        g_3637f8 = cur + 1;
        return -1;
    }
    return (short)idx;
}
