#include "symbols.h"

/* charRes_get 0x18DA90, 64 bytes */
char *charRes_get(unsigned short a)
{
    return (char *)&g_charRes[g_charSlot[a]];
}
