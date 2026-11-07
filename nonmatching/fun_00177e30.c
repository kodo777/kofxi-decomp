/* NON-MATCHING best attempt: best 78.3%: target keeps 12 in a2 (li before first branch, real 3-op mult 12*n); ours const-folds to sll/addu shifts. Tried plain const, register int, int sz assigned at top, unsigned char sz; none stop folding. Reg alloc (s1=e,s0=s,s2=n) also differs. */
#include "symbols.h"

extern char g_9bacf0[];
extern int g_9baf70[][3];
extern int g_9bad78;
extern int FUN_001a5270(void *, int, int);

int FUN_00177e30(unsigned short idx) {
    unsigned char *s;
    int *e;
    int n;
    int p;
    unsigned char sz;

    sz = 12;
    if (g_9bacf0[idx] != 0) {
        return 0;
    }
    e = g_9baf70[idx];
    if (e[0] == 0) {
        s = (unsigned char *)g_9ba580[idx];
        n = s[20] * s[21];
        p = FUN_001a5270(&g_9bad78, (sz * n + 31) & ~31, sz);
        if (p == 0) {
            return 0;
        }
        e[0] = p;
        e[1] = n;
        e[2] = *(int *)(s + 4);
        return 1;
    }
    return e[2] != 0;
}
