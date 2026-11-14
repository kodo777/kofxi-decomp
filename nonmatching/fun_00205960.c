/* NON-MATCHING best attempt: best 83.0%: size matches (720), remaining diffs are s-reg allocation (a/b/c land in s5/s4/s3 vs target s2/s1/s6) and stack slot order of hi/lo/r; step hoisted out of inner while helped; tried param reuse, decl order, !(f()!=0) temp z */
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
            p = D_39A200 + t * 4;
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
                    signed char step = (lo < 39) ? 3 : 2;
                    while (i == 0 || hi != cur) {
                        p += step;
                        FUN_00205c30(*p, &hi, &r);
                        p = D_39A200 + *p * 4;
                        z = !(FUN_002076f0(hi) != 0);
                        if (!z) {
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
                if (*q == -1) {
                    lo = 255;
                    break;
                }
                FUN_00205c30(*q, &hi, &lo);
                p = D_39A200 + *q * 4;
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
