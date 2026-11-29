#include "symbols.h"

extern char s_405490[];
extern void FUN_0010f948(char *s);
extern int FUN_002ed460(unsigned char *p, int n);

/* net_sendOrderSelect 0x351390, 144 bytes */
/* desc: sends the local side's three order bytes to the peer */
int net_sendOrderSelect(void)
{
    unsigned char buf[4];
    int i;

    net_tickTimeout();
    i = g_9e9490;
    buf[0] = g_sides[i].b28;
    buf[1] = g_sides[i].b29;
    buf[2] = g_sides[i].b2a;
    FUN_0010f948(s_405490);
    return FUN_002ed460(buf, 4) != 0;
}
