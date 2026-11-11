#include "symbols.h"
extern void FUN_0017d830(unsigned char *a);
extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);

/* FUN_0017e540 0x17E540, 400 bytes */
void FUN_0017e540(int *arg0)
{
    int i;
    unsigned char n;
    unsigned char *p;
    unsigned short r;
    int s;
    int off;
    int t;
    unsigned short h;

    n = 0;
    i = 0;
    r = 0;

    do {
        if (g_9bdb10 & (1 << i)) n++;
        i++;
    } while (i < 4);
    p = *(unsigned char **)((char *)arg0 + 0x10);
    s = p[0];
    off = s * 0x248;
    t = *(int *)(*(int *)((char *)&g_sides[0].w64[0] + off) + 0x10);
    if (n > 1) {
        if (!(*(unsigned char *)(t + 0x4f0) & 0x80)) {
            r = FUN_00171b30(FUN_00171ab0(s), 2);
        }
    } else {
        r = FUN_00171b30(FUN_00171ab0(s), 2);
    }
    FUN_0017d830(p);
    if (r & 0x1f00) g_1d4d918 |= 0x40;
    h = *(unsigned short *)((char *)&g_sides[0].h12 + off);
    if ((h & 1) || (h & 2)) ((unsigned char *)&g_9bb838)[s] = 0xff;
    if (g_9bb838 == 0xffff) g_1d4d918 |= 0x40;
}
