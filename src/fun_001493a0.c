#include "symbols.h"

extern int FUN_00160f80(int a, int b, unsigned short x, unsigned short y, int e);

/* FUN_001493a0 0x1493a0, 96 bytes */
int FUN_001493a0(unsigned short *p, unsigned char *q)
{
    if (q[0x438] & 2) {
        unsigned short x = p[1];
        unsigned short y = p[2];
        if (*p != 0) {
            FUN_00160f80(2, 4, x, y, (int)q);
        } else {
            FUN_00160f80(1, 4, x, y, (int)q);
        }
    }
    return 3;
}
