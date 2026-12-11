/* NON-MATCHING best attempt: best 97.2%: D rule part 3 (nop) is what breaks: target beq into case 0x10 gets a nop although its target's first insn 'li v0,1' is plain, so that block head is a label/pinned or kind-5 insn, and in that block 'li v0,1; b end; nop' the b's own li is not used for the slot (rule 1 fails too): looks like a compare folded to constant after scheduling (andi s0 also gone). Ours 'return d < 0x10000' = real lui/slt and beql+andi copy (rule 2, 2+ preds). Tried 2026-12-12: return t==0x10 (sltiu, worse), if(d<0x10000) return 1; break (real compare), static inline ret_one() (merges with case 0), if(d<0xffff8000u) (sltiu -0x8000 kept), #pragma opt_repositioncode on (no change, 97.2). Next: a float/loop-derived constant, or opt_crossjump/peephole pragmas with plain return 1 to stop the merge with case 0. */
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
