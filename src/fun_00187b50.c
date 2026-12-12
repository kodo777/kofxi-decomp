#include "symbols.h"

/* actor_regenStunGauge 0x187B50, 208 bytes: per-frame regeneration of a team member's SideMember.stunGauge up to 0x70,
 * one step every a[13] frames (timer block at actor + 0x4A6). The member address is written as byte arithmetic
 * (member*0x20 + side base, then +0x14C) so CW keeps the target's add order. */
/* desc: On a timer, refills member stun gauge up to 0x70. */
void actor_regenStunGauge(char *p)
{
    unsigned v = *(unsigned *)(p + 0xdc);
    short *m = (short *)(((v & 0x30) >> 4) * 0x20 + ((char *)g_sides + ((v & 0xc) >> 2) * 0x248) + 0x14c);
    short *a = (short *)(p + 0x4a6);
    unsigned char fl = *(unsigned char *)(p + 0x4f0);
    int d;
    if (!(fl & 0x80) && !(g_1d4d918 & 0x10100)) {
        d = a[14];
        if (m[6] < 0x70) {
            short n = a[12] - 1;
            a[12] = n;
            if (n < 0) {
                a[12] = a[13];
                m[6] = m[6] + d;
                if (m[6] > 0x70) m[6] = 0x70;
            }
        }
    }
}
