/* NON-MATCHING best attempt: best 97.9%: not a delay-slot (b198 rule) difference: every branch slot and branch-likely already matches (beqzl/beql copies, moved slots); the only miss is an 8-byte alignment nop. Target aligns only branch targets inside loops (15ce80, 15ce90 padded; 15ce44/15ceac/15ce24 outside loops unaligned, loop heads 15cec4 unaligned); ours also pads the clr-loop exit label (nop before andi, ours andi at 15ce28), which shifts 15ce24-15ce7c by +4 so target's pad at 15ce7c is not needed. Pad stays put whatever follows: tried 2026-12-12 clr loop inlined by hand (97.9), clr as for(k=4;k;k--) (unrolled to 4 sb, 91.8), case-1 loop with explicit pointers (95.9), 1st switch as nested if (bne, 95.3), if(p==0) goto label guard (97.9). Left: something in the clr/guard shape marks its exit block as loop-internal for the aligner (not the delay-slot filler); permuter, or a different guard source (e.g. a struct/array ctor-like form) */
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
