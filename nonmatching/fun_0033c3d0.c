/* NON-MATCHING best attempt: best 96.4%: only diff is first-emitted group compare (0x800) beql v1,v0,end + move v0,zero (target: beq to r=0 block + nop). Retry 3 tried: group break + trailing return 0 (78.0%, block merges into epilogue), if-chain with || (worse), 0x1000/0 merged as one return 0 + default return 1 (worse), default label placed first (96.4%, no change), nested switch (outer 0/0x1000, inner group/default) (96.4%, identical). Compare order = reverse source label order. Not yet tried: short/char m, goto, ternary, permuter */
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
    case 0x1000:
        return 0;
    case 0x0:
        return 0;
    default:
        switch (m) {
        case 0x100:
        case 0x200:
        case 0x400:
        case 0x800:
            r = 0;
            break;
        default:
            r = 1;
            break;
        }
        break;
    }
    return r;
}
