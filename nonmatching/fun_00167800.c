/* NON-MATCHING best attempt: best 98.6%: FIX for K = block1 ladder assigns ext=0 in all 3 arms (redundant same-const stores stop CW folding ext, keeps s5), lims short, sum written on the left (sum > (short)lim {} else cnt++) = regs/order match. Left: block2 r&4 arm should probably be a redundant 'ext = 0;' (target has b end after andi 4; empty arm drops it, 0x70 adds li); compare gives slt at,v0,v1 + bnezl at, target slt v0 + bnezl v0 (try long sum temp then if ((short)lim >= s) cnt++, or a !(...) form) */
#include "symbols.h"

extern int FUN_00167e00(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);
extern short FUN_0018cc20(int a, int b);

/* FUN_00167800 0x167800, 512 bytes */
int FUN_00167800(char *a, char *b)
{
    int cnt;
    long ext;
    short lim0, lim1;
    int i;
    unsigned char r;
    ext = 0;
    cnt = 0;
    i = (*(unsigned int *)(a + 0xdc) & 0xc) >> 2;
    lim0 = FUN_0018cc20(i, 0);
    lim1 = FUN_0018cc20(i, 1);
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = FUN_00167e00(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)b,
                         *(unsigned int *)(a + 0xf8));
        if (r & 1) {
            ext = 0;
        } else if (r & 2) {
            ext = 0;
        } else if (r & 4) {
            ext = 0;
        }
    }
    if (ext + ((*(unsigned char *)(b + 0x22) >> 2) & 7) * 0x70
                + (long)(((*(unsigned char *)(b + 0x22) & 3) * 0x70) / 4) > (short)lim0) {
    } else
        cnt++;
    ext = 0;
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = FUN_00167e00(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)b,
                         *(unsigned int *)(a + 0xf8));
        if (r & 1) {
            ext = 0x70;
        } else if (r & 2) {
            ext = 0x70;
        } else if (r & 4) {
        }
    }
    if (ext + ((*(unsigned char *)(b + 0x23) >> 2) & 7) * 0x70
                + (long)(((*(unsigned char *)(b + 0x23) & 3) * 0x70) / 4) > (short)lim1) {
    } else
        cnt++;
    if (cnt == 2)
        return 1;
    return 0;
}
