#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00302cb0 0x302CB0, 96 bytes */
void FUN_00302cb0(unsigned short *p, int a1, int a2, int a3, int a4)
{
    FUN_00302ea0(a1, a2 - 16, a3, p[2], p[3], p[0], p[1], p[2], p[3], a4, 0, ((unsigned char *)p)[8]);
}
