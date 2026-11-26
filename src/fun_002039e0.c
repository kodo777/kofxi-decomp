#include "symbols.h"

typedef struct {
    int f0;
    char pad4[0x1C];
    int f20;
    char pad24[0x500];
    unsigned char tbl[1];
} S2039E0;

extern S2039E0 *g_menuCtx; /* 0x1C09BF8 */
extern unsigned short *g_1c09bf0; /* 0x1C09BF0 */
extern unsigned char D_3998A0[];

/* FUN_002039e0 0x2039E0, 144 bytes */
void FUN_002039e0(char *r, char *g, char *b, int idx, int base)
{
    S2039E0 *s = g_menuCtx;
    unsigned char t = D_3998A0[s->f0];
    unsigned short c = g_1c09bf0[base + ((s->tbl[idx + t * 16] << 4) + (t * 0xC00 + s->f20 * 0x100))];
    *r = (c & 0x7C00) >> 10;
    *g = (c & 0x3E0) >> 5;
    *b = c & 0x1F;
}
