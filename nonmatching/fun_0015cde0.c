/* NON-MATCHING best attempt: no new gain: duplicate/self n=0, n+=0 and extra label-ish conditionals after clr keep 97.9% (388/388) or change size/layout; alignment nop placement unchanged. */
/* NON-MATCHING best attempt: no new gain: direct/different clr loop forms producing the same loop still leave the alignment nop at 0x44 (target has it at 0x9c); pragma sweep and switch/if forms keep 97.9% or worse. */
/* NON-MATCHING best attempt: best 97.9%: only the 8-byte align nop before the clr-loop exit (andi at 15ce28 vs 15ce24). Tried 2026-12-15: while(n--) guard form (90.6), split do{*p=0;p++;n--}while(n) (unrolled, 91.8), nested inline clr_loop inside if(p) (95.9), m=0 moved after clr (97.9, vanishes). Clue: n=0 AFTER clr_bytes removes the exit-block align nop (and the 15ce7c pad shifts back) but moves move a1,zero out of the beqz slot (93.8, prologue reorder): the pad depends on what heads the exit block, so look for a statement there that vanishes yet unmarks the label, or keep n=0 after clr and fix the prologue order */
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
