#include "symbols.h"

/* bullet_cmdSetHomingAngles 0x145D20, 272 bytes */
/* desc: Script command that sets the homing heading angle (mirrored by facing) and the two turn angle limits. */
int bullet_cmdSetHomingAngles(unsigned short *a, unsigned char *b)
{
    unsigned x = a[0];
    if (b[0x8c] & 2) {
        *(float *)(b + 0x78) = (float)x;
    } else {
        int v = (int)(x & 0xffff);
        if (v > 180)
            *(float *)(b + 0x78) = (float)(360 - v % 180);
        else
            *(float *)(b + 0x78) = (float)(180 - v % 180);
    }
    *(float *)(b + 0x7c) = (float)(unsigned)a[1];
    *(float *)(b + 0x80) = (float)(unsigned)a[2];
    return 3;
}
