/* NON-MATCHING best attempt: best 99.5%: only a0/a1 swap for loaded value vs address at the final lw/addu/sw; v volatile via volatile-param prototype, j,i decl order; tried array index, ptr local, single expr (worse), temp copy */
#include "symbols.h"

extern void FUN_00203b00(volatile unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205410 0x205410, 160 bytes */
void FUN_00205410(void)
{
    volatile unsigned int v;
    int j, i;
    for (i = 0; i < 12; i++) {
        for (j = 1; j < 16; j++) {
            char *base;
            int idx;
            unsigned int t;
            FUN_00203b00(&v, i, j);
            base = g_9eb7d0 + 0x40800;
            idx = FUN_00205130(i + 1, j);
            t = v;
            *(unsigned int *)(base + idx * 4) = t;
        }
    }
}
