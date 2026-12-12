/* NON-MATCHING best attempt: best 90.3%: parked retry 2026-11-27 (3 attempts, no gain). New observation: target a<32 path is beqzl v0 / delay 'move v0,s0' then 'sll v1,v0,2' (p = D+t*4 built from a v0 copy of t=a-24, s0) vs ours beqz+nop and sll from s0; tried k=t copy temp (copy-propagated away) and (unsigned)t*4 cast: no change. Register map target: a/b params and loop best/bestd in s2/s1, found s3, i s4, p s5, c s6, step s7; ours a/b s5/s4, i s2, found s1, p s3. End 'if(a==127)a=255' gives bnel vs target bne+nop. Untried: separate best/bestd locals instead of reusing params a/b, t declared as another type, ternary return for 127. */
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
            p = D_39A200 + (unsigned int)t * 4;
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

