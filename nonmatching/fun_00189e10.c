/* NON-MATCHING best attempt: returns a==0?1:0; target has 3 unreachable trailing blocks (move v0,zero; b; nop; move v0,zero) after default b. Plain switch (61.5%) drops them; extra cases add compares. 4 attempts. */
#include "symbols.h"

/* FUN_00189e10 0x189E10, 64 bytes */
int FUN_00189e10(int a)
{
    int r = 1;
    switch (a) {
    case 0:
        break;
    case 1:
        r = 0;
        break;
    default:
        r = 0;
        break;
    case 2:
        r = 0;
        break;
    case 3:
        r = 0;
        break;
    }
    return r;
}
