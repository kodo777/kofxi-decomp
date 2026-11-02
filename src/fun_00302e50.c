#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00302e50 0x302E50, 80 bytes */
void FUN_00302e50(unsigned short *p, int a1, int a2, int a3, int a4, int a5)
{
    FUN_00302ea0(a1, a2 - 16, -22477, a3, a4, p[0], p[1], p[2], p[3], a5, 0, ((unsigned char *)p)[8]);
}
