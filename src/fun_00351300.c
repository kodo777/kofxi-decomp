#include "symbols.h"
extern int FUN_002ed2f0(unsigned char *, int, int *, unsigned char *);

/* net_recvLeaderSelect 0x351300, 144 bytes */
/* desc: receives the peer's leader index into the opposing side */
int net_recvLeaderSelect(void)
{
    unsigned char sp1F;
    unsigned char buf[4];
    int sp14;

    net_tickTimeout();
    if (FUN_002ed2f0(buf, 4, &sp14, &sp1F) != 0 && sp1F != g_9e9490) {
        g_sides[g_9e9488].b01 = buf[0];
        return 1;
    }
    return 0;
}
