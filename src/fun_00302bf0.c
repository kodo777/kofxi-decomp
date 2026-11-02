#include "symbols.h"

extern void FUN_00302f50(int, int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00302bf0 0x302BF0, 96 bytes */
void FUN_00302bf0(unsigned short *p, int a1, int a2, int a3, int a4)
{
    FUN_00302f50(a1, a2 - 16, a3, p[2], p[3], p[0], p[1], p[2], p[3], 255, 0, ((unsigned char *)p)[8], a4);
}
