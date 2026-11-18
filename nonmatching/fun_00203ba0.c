/* NON-MATCHING best attempt: best 99.7%: one addu operand swap left. Array view ((u8(*)[16])(x+base+0x524))[c][0] fixes the row add (c*16 first) but flips x+base to (base,x) for both x+base and base+x; int arithmetic (x+(int)base) gives right x+base order but row add flips back (row temp or [c][0x524]), or adds an addiu if +0x524 is inside the cast. Next: permuter on the array-view form */
#include "symbols.h"

extern char D_3998A0[];
extern char D_9BF240[];
extern char *g_menuCtx;

/* FUN_00203ba0 0x203BA0, 176 bytes */
void FUN_00203ba0(unsigned char r, unsigned char g, unsigned char b, int x, int y)
{
    char *base = g_menuCtx;
    unsigned char c = *(unsigned char *)(D_3998A0 + *(int *)base);
    unsigned short *p = (unsigned short *)(D_9BF240 + (c << 10)
        + (y + (*(int *)(base + 0x20) << 8) + (((unsigned char (*)[16])(x + (int)base))[c][0x524] << 4)) * 2);
    unsigned short vb = b & 0x1f;
    unsigned short vg = ((g & 0x1f) << 5) & 0xffff;
    unsigned short vr = ((r & 0x1f) << 10) & 0xffff;
    *p = 0x8000;
    *p |= vb;
    *p |= vg;
    *p |= vr;
}
