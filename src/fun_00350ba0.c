#include "symbols.h"
extern int FUN_00128ef8(void);

extern char s_405398[];
extern void FUN_0010f948(char *s);
extern void FUN_002099d0(void (*fn)(void));
extern int FUN_002ed460(int *p, int n);

/* net_roomSendSeedLoop 0x350ba0, 144 bytes */
/* desc: Sends a random 4-byte seed unless g_9e9490 is set, then advances to the seed receive step. */
void net_roomSendSeedLoop(void)
{
    FUN_0010f948(s_405398);
    if (g_9e9490 != 0) {
        FUN_002099d0(net_roomRecvSeedPoll);
        net_roomRecvSeedPoll();
        return;
    }
    g_1dfbec0 = FUN_00128ef8();
    if (FUN_002ed460(&g_1dfbec0, 4) != 0) {
        FUN_002099d0(net_roomRecvSeedPoll);
        net_roomRecvSeedPoll();
    }
}
