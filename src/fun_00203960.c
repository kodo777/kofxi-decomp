#include "symbols.h"

typedef struct {
    int f0;
    char pad4[0x1C];
    int f20;
    char pad24[0x500];
    unsigned char tbl[1];
} S203960;

extern S203960 *g_1c09bf8; /* 0x1C09BF8 */
extern unsigned char D_3998A0[];
extern unsigned short D_9BF240[];

/* FUN_00203960 0x203960, 128 bytes */
void FUN_00203960(char *r, char *g, char *b, int idx, int base)
{
    S203960 *s = g_1c09bf8;
    unsigned char t = D_3998A0[s->f0];
    int k = base + (s->f20 << 8);
    unsigned short c = *(unsigned short *)((char *)D_9BF240 + (t << 10) +
        ((k + (s->tbl[idx + t * 16] << 4)) << 1));
    *r = (c & 0x7C00) >> 10;
    *g = (c & 0x3E0) >> 5;
    *b = c & 0x1F;
}
