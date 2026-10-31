/* NON-MATCHING best attempt: best 99.7%: only operand order of final addu t2,t2,t3 (row index add) differs; tried x+base order, int cast, row temp, c*16 first */
#include "symbols.h"

extern char D_3998A0[];
extern char D_9BF240[];
extern char *g_1c09bf8;

/* FUN_00203ba0 0x203BA0, 176 bytes */
void FUN_00203ba0(unsigned char r, unsigned char g, unsigned char b, int x, int y)
{
    char *base = g_1c09bf8;
    char *row = (char *)(x + (int)base);
    unsigned char c = *(unsigned char *)(D_3998A0 + *(int *)base);
    unsigned short *p = (unsigned short *)(D_9BF240 + (c << 10)
        + (y + (*(int *)(base + 0x20) << 8) + (*(unsigned char *)(c * 16 + row + 0x524) << 4)) * 2);
    unsigned short vb = b & 0x1f;
    unsigned short vg = ((g & 0x1f) << 5) & 0xffff;
    unsigned short vr = ((r & 0x1f) << 10) & 0xffff;
    *p = 0x8000;
    *p |= vb;
    *p |= vg;
    *p |= vr;
}
