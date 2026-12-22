#include "symbols.h"

extern int FUN_002076f0(int c);
extern void FUN_00205c30(int a, int *b, int *c);
extern int FUN_00123140(int a);
extern unsigned char D_3998A0[];
extern signed char D_39A200[][4];

/* FUN_00205960 0x205960, 720 bytes */
int FUN_00205960(int a, int b, unsigned int c)
{
    int hi;
    int lo;
    int r;
    signed char step;
    signed char *p;
    signed char *next;
    int i;
    int found;
    int best;
    unsigned int bestd;
    int cur;
    int z;

    if (a == b || b < 33) {
        return b;
    }
    if (a < 32) {
        int t = a - 24;
        if (FUN_002076f0(D_3998A0[b]) != 0) {
            return b;
        }
        p = D_39A200[a - 24];
        FUN_00205c30(t, &hi, &lo);
    } else {
        signed char *q = (signed char *)D_39A200 + (a - 32) * 4;
        q = (signed char *)((int)q + c);
        FUN_00205c30(*q, &hi, &lo);
        p = D_39A200[*q];
    }
    if (c < 2) {
        cur = hi;
        i = 0;
        found = 0;
        bestd = 8;
        best = lo;
        z = !(FUN_002076f0(cur) != 0);
        if (z) {
            while (1) {
                int s = 3;
                if (lo > 38) {
                    s = 2;
                }
                step = s;
                while ((z = !(i != 0)) || hi != cur) {
                    next = (signed char *)(step + (int)p);
                    FUN_00205c30(*next, &hi, &r);
                    p = D_39A200[*next];
                    if (FUN_002076f0(hi)) {
                        unsigned int v = FUN_00123140(r - lo);
                        if (v < bestd) {
                            best = r;
                            bestd = v;
                            found = 1;
                        }
                    }
                    i++;
                }
                if (found == 0) {
                    FUN_00205c30(p[c], &hi, &r);
                    best = r;
                    i = 0;
                    cur = hi;
                    p = D_39A200[p[c]];
                    lo = best;
                    z = !(FUN_002076f0(cur) != 0);
                    if (z) {
                        continue;
                    }
                }
                break;
            }
        }
        return (best == 127) ? 255 : best;
    } else {
        z = !(FUN_002076f0(hi) != 0);
        if (z) {
            while (1) {
                if (p[c] != 255) {
                    FUN_00205c30(p[c], &hi, &lo);
                    p = D_39A200[p[c]];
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
