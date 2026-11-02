#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203a70(unsigned int *out, int a, int b);
extern char *g_9eb7d0; /* 0x9EB7D0 */

/* FUN_002054b0 0x2054B0, 96 bytes */
void FUN_002054b0(void)
{
    unsigned int v;
    MenuCtx *c = g_menuCtx;
    unsigned int i = c->f65;
    unsigned char *p = (unsigned char *)(i + (unsigned int)c);
    int r = *(int *)((char *)c + 0x5c) << 4;
    FUN_00203a70(&v, *(p + r + 0x524), c->f64 + 1);
    *(unsigned int *)(g_9eb7d0 + 0x3d4) = v;
}
