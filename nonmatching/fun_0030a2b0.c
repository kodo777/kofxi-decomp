/* NON-MATCHING best attempt: best 99.6%: only load order of args for FUN_00309e20 call differs (target a3,a0,a2; ours a0,a2,a3); tried temps in several orders, typed pointer args, int* indexing */
#include "symbols.h"

extern int g_1d320c0;
int FUN_00309a20(void *);
void FUN_00309e20(char *, char *, unsigned short *, int);

/* FUN_0030a2b0 0x30A2B0, 320 bytes */
void FUN_0030a2b0(int *a)
{
    int *s = (int *)a[4];
    if (s[71] != 0) {
        int v;
        FUN_00103418(g_1d31f00, (void *)g_1d320c0, a + 8);
        if (((unsigned *)a[4])[9] & 0x04000000) {
            FUN_00103418(g_1d31f00, g_1d31f00, g_1d31ec0);
        }
        if (s[70] != 0 || FUN_00309a20(s + 12) == 0) {
            g_1d21e18 += s[71];
            v = s[70];
            if (v == 0) v = s[69];
            FUN_00309ca0(g_1d21e50, g_1d31f00, v, s[68]);
            FUN_00309770(s[95]);
            FUN_00309e20((char *)a[46], g_1d21e50, (unsigned short *)s[72], s[71]);
            g_1d21e30 += s[71];
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, (void *)a[45]);
            g_1d21e10 += 1;
        }
    }
}
