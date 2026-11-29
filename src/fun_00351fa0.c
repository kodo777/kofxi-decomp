#include "symbols.h"

/* net_tickBootDelay 0x351FA0, 48 bytes */
/* desc: decrements the boot delay and returns 1 when it reaches zero */
int net_tickBootDelay(void)
{
    (*(volatile unsigned short *)&g_1dfbe90)--;
    return (*(volatile unsigned short *)&g_1dfbe90) ? 0 : 1;
}
