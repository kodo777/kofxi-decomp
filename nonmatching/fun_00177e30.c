/* NON-MATCHING best attempt: best 78.3%: target keeps 12 in a2 (li in beqz delay slot before first branch, real mult 12*n); ours const-folds to sll/addu. Also tried (retry): static inline helper allocArr(n, sz) with sz=12, sizeof(12-byte struct) macro, short sz local: all still fold, identical 78.3%. Untried: sz as a real function parameter passed by caller (check caller fun_001779c0+0xf0 for a2), volatile/global sz, pragma opt changes. */
#include "symbols.h"

extern char g_9bacf0[];
extern int g_9baf70[][3];
extern int g_9bad78;
extern int FUN_001a5270(void *, int, int);

typedef struct { int a, b, c; } Elem12;
#define allocArr(n, sz) FUN_001a5270(&g_9bad78, ((n) * (sz) + 31) & ~31, (sz))

int FUN_00177e30(unsigned short idx) {
    unsigned char *s;
    int *e;
    int n;
    int p;
    short sz = 12;

    if (g_9bacf0[idx] != 0) {
        return 0;
    }
    e = g_9baf70[idx];
    if (e[0] == 0) {
        s = (unsigned char *)g_9ba580[idx];
        n = s[20] * s[21];
        p = allocArr(n, sz);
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
