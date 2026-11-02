#include "symbols.h"

extern int FUN_00160f80(int a, int b, unsigned short x, short y, int e);

/* FUN_00149340 0x149340, 96 bytes */
int FUN_00149340(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        unsigned short x = p[1];
        if (*p != 0) {
            FUN_00160f80(2, 3, x, 0, (int)q);
        } else {
            FUN_00160f80(1, 3, x, 0, (int)q);
        }
    }
    return 2;
}
