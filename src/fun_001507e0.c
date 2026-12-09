#include "symbols.h"
#include "divcheck.h"

extern char g_92f310[];
extern char g_92f320[];
extern char g_35e660[];
extern char g_35e710[];
extern float rand_unitFloat(void);

/* stage_buildRandomOrder 0x1507E0, 352 bytes */
/* desc: picks 8 distinct random entries from per-slot candidate lists into g_92f310, which is later read as the stage id */
void stage_buildRandomOrder(void)
{
    int k;
    int start;
    int idx;
    int v;
    char *p = g_92f320;
    int i;
    int n;
    char *a;
    char *b;
    char *out;
    int j;

    for (k = 0; k <= (18 - 1); k++) {
        g_92f320[k] = 0;
    }
    i = 0;
    a = g_35e660;
    b = g_35e710;
    out = g_92f310;
    do {
        n = *a;
        if (g_settings.arcadeMode == 1) {
            n = *b;
        }
        start = (short)(int)((float)n * rand_unitFloat());
        for (j = 0; j <= n; j++) {
            idx = n;
            idx = (start + j) % idx;
            v = a[idx + 1];
            if (g_settings.arcadeMode == 1) {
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
