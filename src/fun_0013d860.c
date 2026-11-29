#include "symbols.h"

/* com_getTimeRank 0x13D860, 96 bytes */
/* desc: Maps the round timer value in g_415c60 into one of five rank values. */
int com_getTimeRank(void)
{
    if (g_415c60 >= 50) return 0;
    if (g_415c60 >= 40) return 1;
    if (g_415c60 >= 30) return 2;
    if (g_415c60 >= 20) return 3;
    return 4;
}
