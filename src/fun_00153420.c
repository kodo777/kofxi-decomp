#include "symbols.h"

/* FUN_00153420 0x153420, 80 bytes */
extern unsigned short *FUN_00153340(int idx);

int FUN_00153420(int idx)
{
    unsigned short *p = FUN_00153340(1);
    unsigned short i = idx;
    if (*p >= i) {
        return p[i + 1];
    }
    return -1;
}
