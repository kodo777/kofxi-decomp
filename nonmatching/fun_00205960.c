/* NON-MATCHING best attempt: best 90.3%: (83->84.4) direct if(f(hi)) in inner loop, (int)*q==255 gives li 255, inner cond (z=!(i!=0))||hi!=cur gives sltu/xori; (->90.3) c>=2 loop as if(*q!=255){call;p=..}else{lo=255;break}. Left: s-reg alloc a/b in s5/s4 vs s2/s1 (p in s3 vs s5), step ternary/if-else/default-3+if all give slti v0+bnezl vs slti at+bnez, a<32 branch p/call order (both orders tried), addu operand order D+(a-32)*4+c (c+... also tried) */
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
                    signed char step;
                    if (lo < 39) {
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
