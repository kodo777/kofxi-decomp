/* NON-MATCHING best attempt: best 91.5%: first clear loop uses v0/v1 in target but v1/a0 in ours (extra addiu hoist, s4 save order); temps t0/t1 vs a4/a6; tried do-while, pointer-walking, decl order (reverse decl -> s-reg), j=0 after call, separate k counter */
#include "symbols.h"

extern unsigned char g_92f35b;
extern char g_92f310[];
extern char g_92f320[];
extern char g_35e660[];
extern char g_35e710[];
extern float rand_unitFloat(void);

/* FUN_001507e0 0x1507E0, 352 bytes */
void FUN_001507e0(void)
{
    int k;
    int j;
    int start;
    int idx;
    int v;
    char *p = g_92f320;
    int i;
    int n;
    char *a;
    char *b;
    char *out;

    k = 0;
    do {
        p[0] = 0;
        k += 6;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p += 6;
    } while (k < 18);
    i = 0;
    a = g_35e660;
    b = g_35e710;
    out = g_92f310;
    do {
        n = *a;
        if (g_92f35b == 1) {
            n = *b;
        }
        start = (short)(int)((float)n * rand_unitFloat());
        j = 0;
        if (n >= 0) {
            do {
                idx = (start + j) % n;
                v = a[idx + 1];
                if (g_92f35b == 1) {
                    v = b[idx + 1];
                }
                if (g_92f320[v] == 0) {
                    *out = v;
                    g_92f320[v] = 1;
                    break;
                }
                j++;
            } while (j <= n);
        }
        i++;
        a += 18;
        b += 18;
        out++;
    } while (i < 8);
}
