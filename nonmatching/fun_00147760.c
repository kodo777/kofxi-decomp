/* NON-MATCHING best attempt: best 49.4%: stack locals at 0x50 vs target 0x54 (extra 4B slot), target computes trunc(2*s0f*rand) before 3rd rand call with subu in delay slot; ours schedules differently. g_415ccc/cce made unsigned short (target lhu). Tried u16 vs u32 temps, separate d0, casts. */
#include "symbols.h"

extern void FUN_001422c0(unsigned short a, unsigned short b, unsigned short c, short d, short e, void *p);

/* FUN_00147760 0x147760, 400 bytes */
int FUN_00147760(unsigned short *a, unsigned char *obj)
{
    unsigned short p[3][2];
    int i;
    unsigned int s0, s3;

    if (obj[0x438] & 2) {
        p[2][0] = a[0];
        p[1][0] = a[1];
        p[0][0] = a[2];
        p[2][1] = a[3];
        p[1][1] = a[4];
        p[0][1] = a[5];
        i = 2.0f * rand_unitFloat();
        s0 = g_415ccc;
        s0 = (int)(2.0f * (s0 * rand_unitFloat())) - (unsigned short)s0;
        s3 = g_415cce;
        FUN_001422c0(p[2][i], p[1][i], p[0][i], g_415cc8 + s0,
                     g_415cca + ((int)(2.0f * (s3 * rand_unitFloat())) - (unsigned short)s3), obj);
    }
    return 6;
}
