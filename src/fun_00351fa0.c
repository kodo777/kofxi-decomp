#include "symbols.h"

/* FUN_00351fa0 0x351FA0, 48 bytes */
int FUN_00351fa0(void)
{
    (*(volatile unsigned short *)&g_1dfbe90)--;
    return (*(volatile unsigned short *)&g_1dfbe90) ? 0 : 1;
}
