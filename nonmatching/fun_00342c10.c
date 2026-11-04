/* NON-MATCHING best attempt: best 83.6%: target keeps raw a1 copy in s0 (daddu s0,a1,zero) with masked a1 separately, and bnezl/bnel branch-likely polarity; ours masks s0 and uses beqzl/beq. Tried u8/int/uint param types, ternary vs if/else, m2c-literal int form */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00342c10 0x342C10, 144 bytes */
unsigned char FUN_00342c10(unsigned char count, unsigned char cur, unsigned short flags)
{
    unsigned char r = cur;
    if (flags & 0x80) {
        r = (cur != 0) ? cur - 1 : 0;
    } else if (flags & 0x20) {
        int t = count - 1;
        r = (cur != t) ? cur + 1 : t;
    }
    if (r != cur) {
        FUN_0014e3f0(0x125, 0);
    }
    return r;
}
