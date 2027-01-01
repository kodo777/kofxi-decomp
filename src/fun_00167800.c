#include "symbols.h"

extern int actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);

/* actor_checkCmdGaugeCost 0x167800, 512 bytes */
/* desc: Command check that both side gauges cover the entry's two costs. */
int actor_checkCmdGaugeCost(char *a, char *b)
{
    int cnt;
    long ext;
    long s;
    short lim0, lim1;
    int i;
    unsigned char r;
    ext = 0;
    cnt = 0;
    i = (*(unsigned int *)(a + 0xdc) & 0xc) >> 2;
    lim0 = side_getGaugeValue(i, 0);
    lim1 = side_getGaugeValue(i, 1);
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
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
    s = ext + ((*(unsigned char *)(b + 0x22) >> 2) & 7) * 0x70
                + (long)(((*(unsigned char *)(b + 0x22) & 3) * 0x70) / 4);
    if ((short)lim0 >= s)
        cnt++;
    ext = 0;
    if (*(unsigned char *)(b + 0x2a) < 2) {
        r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)b,
                         *(unsigned int *)(a + 0xf8));
        if (r & 1) {
            ext = 0x70;
        } else if (r & 2) {
            ext = 0x70;
        } else if (r & 4) {
            ext = 0;
        }
    }
    s = ext + ((*(unsigned char *)(b + 0x23) >> 2) & 7) * 0x70
                + (long)(((*(unsigned char *)(b + 0x23) & 3) * 0x70) / 4);
    if ((short)lim1 >= s)
        cnt++;
    if (cnt == 2)
        return 1;
    return 0;
}
