#include "symbols.h"

extern int actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, unsigned int e);

/* actor_payCmdGaugeCost 0x1662D0, 544 bytes */
/* desc: Subtracts the stored command's two gauge costs from the actor's gauges. */
int actor_payCmdGaugeCost(char *a)
{
    short s1 = 0;
    short s0;
    int r;
    int v;

    if (*(unsigned char *)(a + 0x3c2) < 2) {
        r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)(a + 0x3ba),
                         *(unsigned int *)(a + 0xf8)) & 0xff;
        if (r & 1) {
            s1 = 0;
        } else if (r & 2) {
            s1 = 0;
        } else if (r & 4) {
            s1 = 0;
        }
    }
    v = *(unsigned char *)(a + 0x3c0);
    if (v & 0x80) {
        s1 += 0x230;
    } else if (v & 0x40) {
        s1 += 112.0f * (((v >> 2) & 7) + (v & 3) / 4.0f);
    }
    *(short *)(a + 0x4da) -= s1;

    s0 = 0;
    if (*(unsigned char *)(a + 0x3c2) < 2) {
        r = actor_getMoveCancelClass(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7),
                         *(unsigned short *)(a + 0xec), *(unsigned short *)(a + 0x3ba),
                         *(unsigned int *)(a + 0xf8)) & 0xff;
        if (r & 1) {
            s0 = 0x70;
        } else if (r & 2) {
            s0 = 0x70;
        } else if (r & 4) {
            s0 = 0;
        }
    }
    v = *(unsigned char *)(a + 0x3c1);
    if (v & 0x80) {
        s0 += 0x1c0;
    } else if (v & 0x40) {
        s0 += 112.0f * (((v >> 2) & 7) + (v & 3) / 4.0f);
    }
    *(short *)(a + 0x4e0) -= s0;
    return 0;
}
