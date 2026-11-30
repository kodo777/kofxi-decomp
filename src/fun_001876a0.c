#include "symbols.h"

/* actor_recoverReserveHealth 0x1876A0, 256 bytes */
/* desc: Slowly raises a reserve (non-point) member's health toward its second health value. */
void actor_recoverReserveHealth(char *p)
{
    short *a;
    short *m;
    char *side;
    unsigned t;
    unsigned v;

    if (g_1d4d918 & 0x10100) return;
    if (*(unsigned char *)(p + 0x4f0) & 0x80) return;
    v = *(unsigned *)(p + 0xdc);
    t = (v & 0x30) >> 4;
    side = (char *)g_sides + ((v & 0xc) >> 2) * 0x248;
    m = (short *)(side + t * 0x20 + 0x14c);
    a = (short *)(p + 0x4a6);
    if (*(unsigned char *)(side + 3) == t) return;
    if (*(int *)(p + 0x49c) & 0x10000) return;
    if (m[5] == m[4]) {
        *(short *)(side + 0x36) = 600;
    } else {
        int d = a[4];
        short n = a[2] - 1;
        a[2] = n;
        if (n < 0) {
            a[2] = a[3];
            m[4] = m[4] + d;
            if (m[5] < m[4]) m[4] = m[5];
        }
    }
}
