#include "symbols.h"

/* FUN_00180070 0x180070, 96 bytes */
void FUN_00180070(unsigned char *p)
{
    *(int *)(p + 1328) = 0;
    *(int *)(p + 1336) &= 0xF0000;
    *(short *)(p + 1332) = 0;
    if (*(int *)(p + 1172) & 0x80) {
        *(short *)(p + 1410) = 0;
        p[1264] &= 0xBF;
        *(int *)(p + 1172) &= ~0x100;
        *(short *)(p + 1210) = 0xF0;
    }
}
