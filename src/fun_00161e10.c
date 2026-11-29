#include "symbols.h"

/* fun_00161e10 0x161E10, 112 bytes */
/* desc: integrates two float channels by 16.16 velocity and adds acceleration to velocity */
void fx_paramStep(int *p)
{
    ((float *)p)[0] = ((float *)p)[0] + math_fixed16ToFloat(p[2]);
    p[2] = p[2] + p[4];
    ((float *)p)[1] = ((float *)p)[1] + math_fixed16ToFloat(p[3]);
    p[3] = p[3] + p[5];
}
