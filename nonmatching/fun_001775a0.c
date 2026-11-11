/* NON-MATCHING best attempt: best 91.2%: idx>=n early return compiles to beqzl (target slt/bnez + b to separate epilogue), loop head blez/move a2 ordering differs, p/n register order; tried nested if/else, long arg, for-loop forms */
#include "symbols.h"

extern short g_3637d8;
extern char g_9bad80[];
extern unsigned char g_9bacf0[];
extern unsigned char g_9bac60[];
extern int g_9ba380[];
extern char g_9bad78[];
extern void *g_9ba7d8;
extern int FUN_00198390(void *p);
extern int FUN_001985d0(int a, void *b, void *c, void *d);
extern void FUN_001774e0(void);

/* FUN_001775a0 0x1775A0, 432 bytes */
void FUN_001775a0(long arg)
{
    short idx = arg;
    int n = *(unsigned short *)(g_9baf68 + 4);
    int i;
    int *p;

    if (idx >= -1) {
        if (idx >= n) {
            return;
        } else if (FUN_00198390(g_9baf68) != 0 && g_3637d8 < 0) {
            if (idx < 0) {
                i = 0;
                if (n > 0) {
                    int *a = g_9ba380;
                    char *b = g_9bad80;
                    for (; i < n; i++, a++, b++) {
                        if (*a != 0 && *b == 0) {
                            arg = (short)i;
                            break;
                        }
                    }
                }
                idx = arg;
                if (idx < 0) return;
            }
            p = &g_9ba580[idx];
            if (*p == 0) {
                *p = FUN_001985d0(g_9ba380[idx], g_9ba7d8, g_9bad78, FUN_001774e0);
                if (*p != 0) {
                    g_9bacf0[idx] = 1;
                    g_9bac60[idx] |= 0x10;
                    g_3637d8 = arg;
                } else {
                    g_9bacf0[idx] = 0;
                    g_9bac60[idx] &= 0xef;
                    g_3637d8 = -1;
                }
            }
        }
    }
}
