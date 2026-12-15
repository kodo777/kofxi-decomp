/* NON-MATCHING best attempt: best 97.2%: unchanged. Tried 2026-12-15: 'one: return 1;' label (merged with case 0, worse), return d >= 0 (not folded: slt+xori), return !(d >> 16) (folded early, merges with case 0), #pragma opt_dead_code off (no change), if (d<394) return 1; return 1; (merged). CW folds neither d>=0 nor d<0x10000 for u16 d, while any front-end fold merges the block with case 0; target needs a fold between crossjump and delay-slot fill. Next: peephole/opt_propagation/opt_common_subs pragmas with d<0x10000, or d as int local holding the u16 so only a BE peephole (andi 0xffff; srl 16) can fold */
#include "symbols.h"

/* FUN_00183340 0x183340, 560 bytes */
int FUN_00183340(char *a, char *b)
{
    unsigned short d;
    unsigned char k;
    unsigned char t;
    unsigned char s;
    int f = *(int *)(a + 0x49c);

    if (!(f & 0x800) && (!(f & 0x400) || (*(int *)(b + 0x494) & 0x200)) &&
        (*(int *)(a + 0x490) & 1) && !(*(int *)(b + 0x48c) & 0x6000)) {
    d = math_fabsf(*(short *)a - *(short *)b);
    s = com_getMoveRangeLimit(*(unsigned char *)(a + 0x204));
    k = actor_getAnimAttrType(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7), *(unsigned short *)(a + 0xec));
    t = k & 0xf0;
    switch (s) {
    case 0:
        switch (t) {
        case 0x70:
        case 0x60:
        case 0x50:
        case 0x40:
        case 0x30:
            if (d < 480) return 1;
            break;
        case 0x20:
            if (d < 394) return 1;
            break;
        case 0x10:
            return d < 0x10000; /* 97.2%: same size; target folds this compare late to 'li v0,1; b end; nop' */
        case 0:
            return 1;
        }
        break;
    case 1:
        if (d < 88) return 1;
        break;
    case 2:
        if (d < 191) return 1;
        break;
    case 3:
        if (d < 288) return 1;
        break;
    case 4:
        if (d < 484) return 1;
        break;
    case 5:
        return 1;
    case 6:
        break;
    }
    }
    return 0;
}
