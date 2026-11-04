/* NON-MATCHING best attempt: best 77.1%: target loads all 6 fields into temps then moves v1->a0,v0->a1 after the add; ours schedules loads in arg order (and copies a0 to a6 with ushort params). Tried ushort/int/unsigned params, locals in load order, cast vs mask */
#include "symbols.h"

extern void FUN_003239e0(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, int f);

/* FUN_003282b0 0x3282B0, 80 bytes */
int FUN_003282b0(unsigned short *p, unsigned short *q)
{
    FUN_003239e0(q[9], p[1], (p[0] + q[11]) & 0xffff, q[12], q[13], ((short *)q)[10]);
    return 2;
}
