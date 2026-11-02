#include "symbols.h"

extern int FUN_00160f80(int a, unsigned short idx, short x, short y, int e);

/* FUN_001492e0 0x1492E0, 96 bytes */
int FUN_001492e0(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        if (*p != 0) {
            FUN_00160f80(2, 1, 0, 0, (int)q);
        } else {
            FUN_00160f80(1, 1, 0, 0, (int)q);
        }
    }
    return 1;
}
