/* NON-MATCHING best attempt: best 93.5%: inlined static clr_bytes(p,n){if(p)do*p++=0;while(--n);} gave the a0!=NULL check; index counters n/m with n=0 reset after case 1 loop keep the k*4+sp index; switch case 1 listed before case 0 gives the 0-test-first order (74->93.5%). Left: second-switch loop counter i in t0 is scheduled after s0/s1 increments in ours, prologue move/sq order, case-1 loop counter reg (a4 vs t0), 1st switch beqzl delay (ours no likely). Try: pointer pf for flags in 2nd loop, i decl order, permuter */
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
void FUN_0015cde0(float *dst, float *src, unsigned char type)
{
    float b[2];
    float a[2];
    unsigned char flags[4];
    int n;
    int m;
    int i;

    clr_bytes(flags, 4);
    n = 0;
    switch (type) {
    case 1:
        FUN_0015ca80(1, flags, src);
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
    for (i = 0; i < 4; i++) {
        switch (flags[i]) {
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
        src += 4;
        dst += 4;
    }
}
