/* NON-MATCHING best attempt: no new gain: only the 2-word prologue lui a0/v1 swap remains; reading g_9ba7c0 into a local/pointer earlier, reordering cnt/arg/s3, types, and pragmas either keep 99.9% or perturb the schedule/loads (93-98.7%); 90s -j1 permuter base score 20 found no score-0 output. */
/* NON-MATCHING best attempt: best 99.9%: (was 99.2%) fixed f/e s1/s2 swap: f and e declared at top as pointer induction vars, 'i = g_9ba7c0; if (i < cnt) { f = &g_9bac60[i]; e = (unsigned *)(g_9baf70 + i*12); do {...} while (f++, e += 3, ++i < cnt); }' (for-loop form put setup before the bound test, 86.5%; 'i++, f++, e+=3' order gave 99.5% latch order). Remaining: only prologue lui a0/v1 swap (g_9ba7c0 vs g_9baf68 lui temps n117/n126; colorsolve: create g_9ba7c0's lui before g_9baf68's). Folding cnt load into the compare 'g_9ba7c0 >= (cnt = ...)' reorders loads, 98.4%. Next: permuter on prologue only, or read g_9ba7c0 into a local before cnt */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define result_isTimeBudgetSpent FUN_00178040_shared_h
#define FUN_0019f390 FUN_0019f390_shared_h
#include "symbols.h"
#undef result_isTimeBudgetSpent
#undef FUN_0019f390

extern unsigned short g_9ba7c0;
extern unsigned short g_9ba7b8;
extern unsigned short g_363800;
extern unsigned char g_9bac60[];
extern unsigned char g_9babe0[];
extern unsigned char g_9baf70[];
extern int g_9ba380[];
extern int g_9ba7d8;
extern void gfx_bindTextureStub(void *p);
extern void FUN_0019f390(int i);
extern int result_isTimeBudgetSpent(int a);
extern void result_freeHeapPtr(void *p);

static inline int busy_check(int a)
{
    int b = result_isTimeBudgetSpent(a) != 0;
    return b ^ 1;
}

/* FUN_001770d0 0x1770D0, 640 bytes */
void FUN_001770d0(void)
{
    int i;
    int j;
    int s3;
    int arg;
    int cnt;
    unsigned char *f;
    unsigned *e;
    cnt = *(unsigned short *)((char *)g_9baf68 + 4) ^ (g_9ba7c0 ^ g_9ba7c0);
    arg = g_9ba7d8;
    s3 = 0;
    if (g_9ba7c0 >= cnt) {
        g_9ba7c0 = 0;
    }
    i = g_9ba7c0;
    if (i < cnt) {
    f = &g_9bac60[i];
    e = (unsigned *)(g_9baf70 + i * 12);
    do {
        if ((*f & 0x40) && (*f & 0xa) && (*f & 0x80)) {
            if (!(*f & 8)) {
                if (*f & 2) {
                    *f |= 8;
                }
                continue;
            }
            if (e[0] != 0) {
                int n;
                gfx_bindTextureStub(e);
                if (i == g_363800) {
                    s3 = g_9ba7b8;
                }
                n = e[1];
                for (j = s3; j < n; j++) {
                    if (!busy_check(arg)) {
                        g_9ba7b8 = j;
                        return;
                    }
                    FUN_0019f390(j);
                }
            }
            g_363800 = -1;
            g_9ba7b8 = 0;
            result_freeHeapPtr(e);
            e[1] = 0;
            g_9babe0[i] = 1;
            e[2] = 0;
            if (*f & 2) {
                result_freeHeapPtr(&g_9ba580[i]);
                result_freeHeapPtr(&g_9ba380[i]);
                *f &= 0xd3;
            }
            *f &= 0xbc;
            *f &= 0x7f;
            if (result_isTimeBudgetSpent(arg) != 0) {
                return;
            }
        }
    } while (f++, e += 3, ++i < cnt);
    }
    g_9ba7c0 = 0;
}
