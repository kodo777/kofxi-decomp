#include "symbols.h"

extern float FUN_001a0630(int a);

/* fun_00161e10 0x161E10, 112 bytes */
void FUN_00161e10(int *p)
{
    ((float *)p)[0] = ((float *)p)[0] + FUN_001a0630(p[2]);
    p[2] = p[2] + p[4];
    ((float *)p)[1] = ((float *)p)[1] + FUN_001a0630(p[3]);
    p[3] = p[3] + p[5];
}
