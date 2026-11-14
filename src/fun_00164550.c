#include "symbols.h"
#include "scene.h"

/* FUN_00164550 0x164550, 144 bytes */
short FUN_00164550(unsigned int arg)
{
    int i = 0;
    unsigned char s = (arg & 0xc) >> 2;
    int *p = (int *)&g_sides[s];
    while (i < (g_settings.opt0 == 1 ? 8 : 16)) {
        if (p[0xc0 / 4] == 0)
            return (short)i;
        p++;
        i++;
    }
    return -1;
}
