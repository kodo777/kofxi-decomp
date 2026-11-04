#include "symbols.h"

extern float math_fabsf(float x);
extern int *FUN_00189f60(int a);

/* FUN_0018ad40 0x18AD40, 160 bytes */
unsigned short FUN_0018ad40(int a)
{
    int *p = FUN_00189f20(a);
    int *q = FUN_00189f60(a);
    unsigned short r = (unsigned short)math_fabsf((float)(*(short *)p[4] - *(short *)q[4]));
    return r;
}
