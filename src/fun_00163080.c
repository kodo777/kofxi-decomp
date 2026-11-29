#include "symbols.h"

/* side_findFreeExtraSlot 0x163080, 128 bytes */
/* desc: returns the index of the first zero entry among the member's two slots at side+0x90 */
int side_findFreeExtraSlot(unsigned int a)
{
    unsigned char side = (a & 0xc) >> 2;
    int i = (unsigned char)(((a & 0x30) >> 4) * 2);
    int end = i + 2;
    int *p;
    if (i < end) {
        p = (int *)&g_sides[(unsigned char)side] + i;
        do {
            if (p[0x24] == 0)
                return i;
            i++;
            p++;
        } while (i < end);
    }
    return i;
}
