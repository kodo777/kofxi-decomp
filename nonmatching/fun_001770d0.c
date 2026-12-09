/* NON-MATCHING best attempt: best 99.2%: (was 96.9%) fixed: inline helper 'static inline int busy_check(int a){int b = result_isTimeBudgetSpent(a) != 0; return b ^ 1;}' with 'if (!busy_check(arg)) {g_9ba7b8 = j; return;} FUN_0019f390(j);' gives the target sltu/xori/bnezl; declaring 'int i; int j; int s3; int arg; int cnt;' at the top (j moved out of the inner block) fixes s3/s4/s5. Remaining: f/e swapped (target s2=f s1=e, ours s1=f s2=e; swapping their declaration order reorders the address computation instead, 92.6%) and the lui a0/v1 swap in the prologue. Next: declare f/e at function top, or try the permuter */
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
    cnt = *(unsigned short *)((char *)g_9baf68 + 4);
    arg = g_9ba7d8;
    s3 = 0;
    if (g_9ba7c0 >= cnt) {
        g_9ba7c0 = 0;
    }
    for (i = g_9ba7c0; i < cnt; i++) {
        unsigned char *f = &g_9bac60[i];
        unsigned *e = (unsigned *)(g_9baf70 + i * 12);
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
    }
    g_9ba7c0 = 0;
}
