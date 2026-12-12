#include "symbols.h"

/* actor_tickGaugeLockTimer 0x1879A0, 128 bytes */
/* desc: Counts down the timer at 0x4ba and keeps flag 0x200 of 0x49c, which blocks changes to member stun gauge, while it runs. */
void actor_tickGaugeLockTimer(char *p)
{
    char *q = p + 0x4A6;
    if (!(*(unsigned char *)(p + 0x4F0) & 0x80) && !(g_1d4d918 & 0x10100)) {
        short t;
        *(int *)(p + 0x49C) |= 0x200;
        t = *(short *)(q + 0x14);
        if (t != 0) {
            *(short *)(q + 0x14) = t - 1;
        }
        if (!(*(unsigned char *)(p + 0x4F0) & 0xC0) && *(short *)(q + 0x14) == 0) {
            *(int *)(p + 0x49C) &= ~0x200;
        }
    }
}
