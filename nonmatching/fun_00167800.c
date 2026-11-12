/* NON-MATCHING best attempt: best ~85%: target keeps first extra-term as a live reg s5 (zero, not folded) and reuses lim0's reg for second; ours folds ext=0 and uses 5 saved regs; long/short casts for lim tried, ladder shape ok */
#include "symbols.h"

extern int FUN_00167e00(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);
extern short FUN_0018cc20(int a, int b);

/* FUN_00167800 0x167800, 512 bytes */
int FUN_00167800(char *a, char *b)
{
    long ext = 0;
    int cnt = 0;
    int i;
    long lim0, lim1;
    long ext2;
    unsigned char r;
    i = (*(unsigned int *)(a + 0xdc) & 0xc) >> 2;
    lim0 = FUN_0018cc20(i, 0);
    lim1 = FUN_0018cc20(i, 1);
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = FUN_00167e00(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)b,
                         *(unsigned int *)(a + 0xf8));
        if (r & 1) {
        } else if (r & 2) {
        } else if (r & 4) {
        }
    }
    if ((short)lim0 >= ext + ((*(unsigned char *)(b + 0x22) >> 2) & 7) * 0x70
                + (((*(unsigned char *)(b + 0x22) & 3) * 0x70) / 4))
        cnt++;
    ext2 = 0;
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = FUN_00167e00(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)b,
                         *(unsigned int *)(a + 0xf8));
        if (r & 1) {
            ext2 = 0x70;
        } else if (r & 2) {
            ext2 = 0x70;
        } else if (r & 4) {
            ext2 = 0x70;
        }
    }
    if ((short)lim1 >= ext2 + ((*(unsigned char *)(b + 0x23) >> 2) & 7) * 0x70
                + (((*(unsigned char *)(b + 0x23) & 3) * 0x70) / 4))
        cnt++;
    if (cnt == 2)
        return 1;
    return 0;
}
