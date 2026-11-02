/* NON-MATCHING best attempt: best 97.4%: slt dest v1 vs v0 and bnez vs bnezl (likely branch with li -1 in delay slot); tried if(!(p[0]<idx)) with ret=-1 preset, else forms, early return, ret=0 preset */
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
