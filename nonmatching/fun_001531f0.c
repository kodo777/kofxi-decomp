/* NON-MATCHING best attempt: best 97.4%: slt dest v1 vs v0 and bnez vs bnezl; retry (3 attempts) all 77.0% (beqzl at + b, lhu into v0): ternary+comma expr, flipped compare idx>p[0] early return, int n=p[0] temp in if/else */
#include "symbols.h"

int FUN_001531f0(unsigned short *out, int idx)
{
    unsigned short *p = (unsigned short *)FUN_00152ae0(6);
    unsigned short *base = p + 1;
    if (p[0] < idx) {
        return -1;
    } else {
        unsigned short *e = base + idx * 2;
        out[0] = e[0];
        out[1] = e[1];
        return 0;
    }
}
