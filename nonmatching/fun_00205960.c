/* NON-MATCHING best attempt: best 94.1%: parked 2026-12-16 (3 attempts). Gain 90.3->94.1 from writing p = D_39A200 + (a - 24) * 4 as its own expression (t = a-24 kept only for the call arg): fixes the beqzl/'move v0,s0' copy block. Separate best/bestd locals instead of reusing params a/b: 89.0% (target keeps param a in the loop-best register s2, so reuse is right). 'p = step + p' and 'q = c + (D+...)' operand swaps: no change (addu s0,v0,s6 / addu s5,s7,s5 still reversed). Remaining: colouring only, a/b s5/s4 vs s2/s1, i/found s2/s1 vs s4/s3, p s3 vs s5; colorsolve wants a before i (i cost 329 -> 37) and b before found; step if/else gives bnezl+v0 vs target bnez+v1. Untried: ternary step, ternary return for 127, i/found as a different loop shape lowering i's cost. */
#include "symbols.h"

extern int FUN_002076f0(int c);
extern void FUN_00205c30(int a, int *b, int *c);
extern int FUN_00123140(int a);
extern unsigned char D_3998A0[];
extern signed char D_39A200[];

/* FUN_00205960 0x205960, 720 bytes */
int FUN_00205960(int a, int b, unsigned int c)
{
    int hi;
    int lo;
    int r;
    signed char *p;
    signed char *q;
    int i;
    int found;
    int z;

    if (a == b || b < 33) {
        return b;
    }
    {
        if (a < 32) {
            int t = a - 24;
            if (FUN_002076f0(D_3998A0[b]) != 0) {
                return b;
            }
            p = D_39A200 + (a - 24) * 4;
            FUN_00205c30(t, &hi, &lo);
        } else {
            q = (signed char *)D_39A200 + (a - 32) * 4 + c;
            FUN_00205c30(*q, &hi, &lo);
            p = D_39A200 + *q * 4;
        }
        if (c < 2) {
            int cur = hi;
            i = 0;
            found = 0;
            b = 8;
            a = lo;
            z = !(FUN_002076f0(cur) != 0);
            if (z) {
                while (1) {
                    signed char step;
                    if (lo <= 38) {
                        step = 3;
                    } else {
                        step = 2;
                    }
                    while ((z = !(i != 0)) || hi != cur) {
                        p += step;
                        FUN_00205c30(*p, &hi, &r);
                        p = D_39A200 + *p * 4;
                        if (FUN_002076f0(hi)) {
                            unsigned int v = FUN_00123140(r - lo);
                            if (v < b) {
                                a = r;
                                b = v;
                                found = 1;
                            }
                        }
                        i++;
                    }
                    if (found == 0) {
                        q = p + c;
                        FUN_00205c30(*q, &hi, &r);
                        a = r;
                        i = 0;
                        cur = hi;
                        p = D_39A200 + *q * 4;
                        lo = a;
                        z = !(FUN_002076f0(cur) != 0);
                        if (z) {
                            continue;
                        }
                    }
                    break;
                }
            }
            if (a == 127) {
                a = 255;
            }
            return a;
        }
        z = !(FUN_002076f0(hi) != 0);
        if (z) {
            while (1) {
                q = p + c;
                if ((int)*q != 255) {
                    FUN_00205c30(*q, &hi, &lo);
                    p = D_39A200 + *q * 4;
                } else {
                    lo = 255;
                    break;
                }
                z = !(FUN_002076f0(hi) != 0);
                if (!z) {
                    break;
                }
            }
        }
        return lo;
    }
    return b;
}
