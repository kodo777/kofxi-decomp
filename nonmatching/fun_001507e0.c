/* NON-MATCHING best attempt: 98.5% with #pragma divbyzerocheck on (include/divcheck.h): the target's bnez/div/break 7 now matches. Left: register-only, temp for lb 1(v1) is t2 in the target / a5 in ours, loop counter t1 vs a6. Queued for the permuter. Older notes: clear loop as for(k<18) g_92f320[k]=0 (CW unrolls x6 like the target). */
#include "symbols.h"
#include "divcheck.h"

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
