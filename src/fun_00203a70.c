#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[]; /* 0x3998A0 */
extern unsigned short D_9BF240[]; /* 0x9BF240 */

/* FUN_00203a70 0x203A70, 144 bytes */
void FUN_00203a70(unsigned int *out, int a, int b)
{
    unsigned int c = *(unsigned short *)((char *)D_9BF240 + (D_3998A0[g_menuCtx->f0] << 10) + ((b + (g_menuCtx->f20 << 8) + a * 16) << 1));
    *out = 0x80000000;
    *out |= (c & 0x7C00) >> 7;
    *out |= (c & 0x3E0) << 6;
    *out |= (c & 0x1F) << 19;
}
