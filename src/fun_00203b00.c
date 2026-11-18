#include "symbols.h"
#include "menuctx.h"

extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern unsigned char D_3998A0[]; /* 0x3998A0 */

/* FUN_00203b00 0x203B00, 160 bytes */
void FUN_00203b00(unsigned int *out, int a, int b)
{
    MenuCtx *s = g_menuCtx;
    unsigned char t = D_3998A0[s->f0];
    int k = t * 0xC00;
    unsigned int c = g_1c09bf0[(a << 8) + (b + (k + (s->tbl[s->f65 + t * 16] << 4)))];
    *out = 0x80000000;
    *out |= (c & 0x7C00) >> 7;
    *out |= (c & 0x3E0) << 6;
    *out |= (c & 0x1F) << 19;
}
