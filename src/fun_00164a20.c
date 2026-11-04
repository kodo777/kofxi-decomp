#include "symbols.h"

/* FUN_00164a20 0x164A20, 128 bytes */
void FUN_00164a20(int *p)
{
    char *q = (char *)p[4];
    if (q) {
        *(unsigned short *)(q + 0x5E0) |= 0x8000;
        {
            int idx = *(unsigned char *)(q + 0x5E4);
            if (!(idx <= -1)) {
                g_sides[(*(unsigned int *)(q + 0xDC) & 0xC) >> 2].w100[idx] = 0;
            }
        }
        p[4] = 0;
        FUN_00155ca0();
    }
}
