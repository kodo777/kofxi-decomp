/* NON-MATCHING best attempt: best 96.4%: switch with cases 0x100..0x800 first then 0x1000, 0; only the 0x800 compare uses beql to shared epilogue instead of beq to the r=0 block (2 insns). Tried ascending/descending switch, if chains, || chain */
#include "symbols.h"

/* FUN_0033c3d0 0x33C3D0, 144 bytes */
int FUN_0033c3d0(unsigned int a)
{
    unsigned int v = a & 0xffff;
    unsigned int m;
    int r;

    if ((a & 0xff) && (v & 0x3f00)) {
        return 1;
    }
    m = v & 0x3f00;
    switch (m) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
        r = 0;
        break;
    case 0x1000:
        r = 0;
        return r;
    case 0x0:
        r = 0;
        return r;
    default:
        r = 1;
        break;
    }
    return r;
}
