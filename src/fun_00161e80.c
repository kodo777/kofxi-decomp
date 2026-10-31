#include "symbols.h"

/* FUN_00161e80 0x161E80, 80 bytes */
int FUN_00161e80(unsigned int arg0)
{
    int *p = *(int **)((char *)g_sideObjTbl + ((arg0 & 0xc) >> 2) * 0x248 + ((arg0 & 0x30) >> 4) * 4);
    if (p != 0) {
        return p[4];
    }
    return 0;
}
