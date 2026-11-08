#include "symbols.h"

/* FUN_00161e80 0x161E80, 80 bytes */
int FUN_00161e80(unsigned int arg0)
{
    int *p = g_sides[(arg0 & 0xc) >> 2].objTbl[(arg0 & 0x30) >> 4];
    if (p != 0) {
        return p[4];
    }
    return 0;
}
