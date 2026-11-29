#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void FUN_002099d0(void (*fn)(void));
extern char s_4052f0[];

/* net_roomCreatedInit 0x350470, 64 bytes */
/* desc: Handles the reply to the 0x1120 packet and moves on to the opponent wait. */
void net_roomCreatedInit(void)
{
    FUN_0010f948(s_4052f0);
    g_9e9478 = 0x10000;
    FUN_002099d0(net_matchWaitInit);
}
