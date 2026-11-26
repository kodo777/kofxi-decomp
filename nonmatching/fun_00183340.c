/* NON-MATCHING best attempt: best 97.2%: case 0x10 'return d < 0x10000;' (or 'return d >= 0;') gives same size 560; only diff left: target 'beq; nop' + block 'li v0,1; b end; nop' (a late-folded compare?), ours beql+andi delay and real lui/slt compare. Tried: return 1 / if(d>=0u) (early fold, shares end: 96.9), if(d<=0xffff[u]) (96.1), if(d>=0) (96.5). Next: compare on t (known 0x10 in case) e.g. 'if (t < 0x20)', a const local limit, or no_branch_likely/opt_repositioncode pragma. */
#include "symbols.h"

extern float math_fabsf(float);
extern unsigned char FUN_0013e6a0(int);
extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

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
    s = FUN_0013e6a0(*(unsigned char *)(a + 0x204));
    k = FUN_00164b90(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7), *(unsigned short *)(a + 0xec));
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
