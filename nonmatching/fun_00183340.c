/* NON-MATCHING best attempt: best 96.1%: one combined if (!(f&0x800) && (!(f&0x400) || b494&0x200) && a490&1 && !(b48c&0x6000)) { switch } return 0; fixed prologue/early-exit branches (87.6->96.1). Inner case order 0x30..0x70/0x20/0x10/0 now lays out like target. Only case 0x10 left: target 'li v0,1; b end; nop' block; plain 'return 1' fills beq delay with li (beql), 'if (d<=0xffff) return 1' (saved) emits a real compare. Next: try a result var/goto for 0x10, or 'return 1' with a different statement shape. */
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
            if (d <= 0xffff) return 1;
            break;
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
