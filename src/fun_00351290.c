#include "symbols.h"
extern void FUN_0010f948(char *s);
extern int FUN_002ed460(unsigned char *p, int n);
extern char s_405470[];

/* fun_00351290 0x351290, 112 bytes */
/* desc: sends the local side's chosen leader index to the peer */
int net_sendLeaderSelect(void)
{
    unsigned char buf[4];

    net_tickTimeout();
    buf[0] = g_sides[g_9e9490].b01;
    FUN_0010f948(s_405470);
    return FUN_002ed460(buf, 4) != 0;
}
