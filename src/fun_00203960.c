#include "symbols.h"
#include "menuctx.h"

extern unsigned char D_3998A0[];
extern unsigned short D_9BF240[];

/* FUN_00203960 0x203960, 128 bytes */
void FUN_00203960(char *r, char *g, char *b, int idx, int base)
{
    MenuCtx *s = g_1c09bf8;
    unsigned char t = D_3998A0[s->f0];
    int k = base + (s->f20 << 8);
    unsigned short c = *(unsigned short *)((char *)D_9BF240 + (t << 10) +
        ((k + (s->tbl[idx + t * 16] << 4)) << 1));
    *r = (c & 0x7C00) >> 10;
    *g = (c & 0x3E0) >> 5;
    *b = c & 0x1F;
}
