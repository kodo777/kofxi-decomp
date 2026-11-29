#include "symbols.h"
extern int FUN_002ed460(unsigned char *p, int n);
extern void FUN_002099d0(void (*fn)(void));
extern unsigned char g_9e94a0;  /* 0x9E94A0 */

/* fun_00351970 0x351970, 80 bytes */
/* desc: sends the local win streak byte every frame until accepted, then waits for the peer's */
void net_sendWinStreakLoop(void)
{
    unsigned char buf[4];

    net_tickTimeout();
    buf[0] = g_9e94a0;
    if (FUN_002ed460(buf, 4) != 0) {
        FUN_002099d0(net_recvWinStreakLoop);
    }
}
