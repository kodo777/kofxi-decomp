#include "symbols.h"

/* bullet_cmdSetCameraModes 0x149A90, 144 bytes */
/* desc: Script command that sets the owning member's camera X and Y request modes and their two target values. */
int bullet_cmdSetCameraModes(unsigned short *a, unsigned char *b)
{
    unsigned int x = a[0];
    unsigned int y = a[1];
    unsigned int f = *(unsigned int *)(b + 0xdc);
    unsigned char *p = (unsigned char *)g_sides + ((f & 0xc) >> 2) * 0x248 + ((f & 0x30) >> 4) * 0x20 + 0x14c;

    if (x != 0) {
        p[0x18] = (x & 0xffff) - 1;
    }
    if (y != 0) {
        p[0x19] = (y & 0xffff) - 1;
    }
    *(unsigned short *)(p + 0x1a) = a[2];
    *(unsigned short *)(p + 0x1c) = a[3];
    return 4;
}
