#include "symbols.h"

extern int g_1dfbdc0;

/* net_getResultButtons 0x351C80, 16 bytes */
/* desc: returns the button value latched for the winning side, used in net mode in place of live pad input */
int net_getResultButtons(void)
{
    return g_1dfbdc0;
}
