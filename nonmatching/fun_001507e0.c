/* NON-MATCHING best attempt: 95.9% (was 91.5%): clear loop as for(k<18) g_92f320[k]=0 (CW unrolls x6 like the target; only v0/v1 vs v1/a0 and at vs v0 left there). Blocker: the target has a divide-by-zero trap around the % (bnez s3; div; break 0,7 = the GNU-as expansion of a rem macro); CW b198 never emits that for % (probed int/short/char divisors), so this function needs a compiler/flag that inserts div traps, or was not plain CW output. */
#include "symbols.h"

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

    for (k = 0; k < 18; k++) {
        g_92f320[k] = 0;
    }
    i = 0;
    a = g_35e660;
    b = g_35e710;
    out = g_92f310;
    do {
        n = *a;
        if (g_settings.opt0 == 1) {
            n = *b;
        }
        start = (short)(int)((float)n * rand_unitFloat());
        for (j = 0; j <= n; j++) {
            idx = (start + j) % n;
            v = a[idx + 1];
            if (g_settings.opt0 == 1) {
                v = b[idx + 1];
            }
            if (g_92f320[v] == 0) {
                *out = v;
                g_92f320[v] = 1;
                break;
            }
        }
        i++;
        a += 18;
        b += 18;
        out++;
    } while (i < 8);
}
