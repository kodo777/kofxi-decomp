#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00302ba0 0x302BA0, 80 bytes */
void FUN_00302ba0(unsigned short *p, int a1, int a2, int a3)
{
    FUN_00302ea0(a1, a2 - 16, -22477, p[2], p[3], p[0], p[1], p[2], p[3], a3, 0, ((unsigned char *)p)[8]);
}
