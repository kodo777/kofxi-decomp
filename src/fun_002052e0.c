#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203a70(unsigned int *out, int a, int b);
extern int FUN_00205130(int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_002052e0 0x2052E0, 176 bytes */
void FUN_002052e0(void)
{
    unsigned int v;
    int i;
    for (i = 0; i < 15; i++) {
        MenuCtx *c = g_menuCtx;
        unsigned int k = c->f65;
        unsigned char *p = (unsigned char *)((unsigned int)c + k);
        int r = *(int *)((char *)c + 0x5c) << 4;
        char *base;
        char *dst;
        FUN_00203a70(&v, *(p + r + 0x524), i + 1);
        base = g_9eb7d0 + 0x20400;
        c = g_menuCtx;
        k = c->f65;
        p = (unsigned char *)((unsigned int)c + k);
        r = *(int *)((char *)c + 0x5c) << 4;
        dst = base + FUN_00205130(*(p + r + 0x524), i + 1) * 4;
        *(unsigned int *)dst = v;
    }
}
