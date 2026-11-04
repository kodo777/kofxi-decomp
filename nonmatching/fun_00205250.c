/* NON-MATCHING best attempt: best 98.9%: only reg-alloc/operand order differs: target 'addu v1,v1,a1' (f5C<<4 + (f65+ctx)) vs ours a1,v1; target keeps v in v1 and index in a0 for final sw, ours swapped. Tried: temp int t, reordered sums, volatile v, base/index locals, pointer-indexed store */
#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_00205250 0x205250, 144 bytes */
void FUN_00205250(void)
{
    unsigned int v;
    int a;
    int i;
    char *base;
    int t = g_menuCtx->f65 + (int)g_menuCtx;
    a = *(unsigned char *)(g_menuCtx->f5C * 16 + t + 0x524);
    FUN_00203a70(&v, a, g_menuCtx->f64 + 1);
    base = g_9eb7d0 + 0x20400;
    i = FUN_00205130(a, g_menuCtx->f64 + 1);
    ((unsigned int *)base)[i] = v;
}
