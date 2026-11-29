#include "symbols.h"
extern int FUN_002ed2f0(unsigned char *, int, int *, unsigned char *);
extern void FUN_002099d0(void (*fn)(void));

/* net_recvWinStreakLoop 0x3519C0, 128 bytes */
/* desc: waits for the peer's win streak byte, stores it as a match number capped at 99 and moves to battle setup */
void net_recvWinStreakLoop(void)
{
    unsigned char sp1F;
    unsigned char buf[4];
    int sp14;

    net_tickTimeout();
    if (FUN_002ed2f0(buf, 4, &sp14, &sp1F) != 0 && sp1F != g_9e9490) {
        g_9e9498 = buf[0];
        if (buf[0] < 99) {
            g_9e9498 = (buf[0] & 0xFF) + 1;
        }
        FUN_002099d0(net_battleStartInit);
    }
}
