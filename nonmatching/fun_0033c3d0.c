/* NON-MATCHING best attempt: best 96.4%: CW always turns the first-emitted compare of the 0x100..0x800 group into beql-to-epilogue (target: plain beq to r=0 block). Retry 2 tried: grouping case 0x1000/0 (78.7%), if(m==0)/if(m==0x1000) before a 4-case switch (still chains first group compare), group labels reordered 0x800 first (96.2%, confirms reverse source order). Not yet tried: different types (short/char m), goto, ternary/bool return, nested switch */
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
