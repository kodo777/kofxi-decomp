/* NON-MATCHING best attempt: best 90.6%: only final branch layout differs (target beqzl w/ dsll32 in delay slot, ours bnez+nop); idx must be int with (short) cast on return; tried short idx, long/short return, ternary, nested ifs */
#include "symbols.h"

extern short g_3637f0;
extern short g_9ba7d0;
extern unsigned char g_9bac60[];
extern int g_9ba380[];

/* FUN_00177350 0x177350, 208 bytes */
long FUN_00177350(void)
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
    if (g_9ba380[idx] == 0 && g_9ba580[idx] == 0) {
        return (short)idx;
    }
    return -1;
}
