#include "symbols.h"

/* director_getCtrlSlot 0x321F90, 80 bytes */
/* desc: Returns the 20-byte control slot entry at bank base of b plus index a. */
char *director_getCtrlSlot(int a, int b)
{
    unsigned short t = director_getBankBase(b);
    return &g_1dcc410[(t + a) * 20];
}
