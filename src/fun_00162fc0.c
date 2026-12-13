#include "symbols.h"

extern int *side_getMemberExtraTask(unsigned a, unsigned char b);

/* side_getMemberExtraWork 0x162FC0, 48 bytes */
/* desc: returns the work pointer of the entry read by FUN_00162f60, null-safe */
int side_getMemberExtraWork(unsigned a, unsigned char b)
{
    int *p = side_getMemberExtraTask(a, b);
    return p ? p[4] : 0;
}
