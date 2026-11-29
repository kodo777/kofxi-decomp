/* NON-MATCHING best attempt: best 97.9%: optsweep hint no_branch_likely on is WORSE here (89.2%, kills the needed beqzl/beql of the 1st switch); kept #pragma no_branch_likely off. n=0 moved BEFORE clr_bytes (fills beqz a0 delay, fixes prologue move/sq order: 93.5->97.6%); explicit pf=flags pointer with pf++ before src/dst += 4 fixes 2nd-loop increment order (97.9%). Left: only an alignment nop placement: ours pads after the clr loop (beqz a0 target 8-aligned, extra nop before andi), target instead pads after case-1 'b; addiu a1,a1,4' (15ce7c) so the case-1 loop head sits at 15ce60; objdiff still shows t0 vs a4 names for case-1 counter/pf but untagged. Try: case-1 loop as pointer/while form, if/else order in case-1 loop, permuter */
#include "symbols.h"

static inline void clr_bytes(unsigned char *p, int n)
{
    if (p != 0) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

/* FUN_0015cde0 0x15CDE0, 400 bytes */
#pragma push
#pragma no_branch_likely off
void FUN_0015cde0(float *dst, float *src, unsigned char type)
{
    float b[2];
    float a[2];
    unsigned char flags[4];
    int n;
    int m;
    int i;
    unsigned char *pf;

    n = 0;
    clr_bytes(flags, 4);
    switch (type) {
    case 1:
        gfx_selectQuadSide(1, flags, src);
        m = 0;
        for (i = 0; i < 4; i++) {
            if (flags[i]) {
                a[n++] = src[i * 4 + 1];
            } else {
                b[m++] = src[i * 4 + 1];
            }
        }
        n = 0;
        break;
    case 0:
        break;
    }
    pf = flags;
    for (i = 0; i < 4; i++) {
        switch (*pf) {
        case 1:
            dst[0] = src[0];
            dst[1] = b[n] + (b[n] - a[n]);
            n++;
            dst[2] = src[2];
            ((int *)dst)[3] = ((int *)src)[3];
            break;
        case 0:
        default:
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            ((int *)dst)[3] = ((int *)src)[3];
            break;
        }
        pf++;
        src += 4;
        dst += 4;
    }
}
#pragma pop
