/* NON-MATCHING best attempt: best 99.7%: only final add.s operand order differs (fv0,fv0,fv1 vs fv1,fv0); ushort param, lo/256.0f + hi; tried hi+lo/256 orders, ushort local, single expr */
#include "symbols.h"

/* FUN_001a0580 0x1A0580, 144 bytes */
float FUN_001a0580(unsigned short a)
{
    unsigned int lo = a & 0xff;
    unsigned int hi = (a >> 8) & 0xff;
    return (float)lo / 256.0f + (float)hi;
}
