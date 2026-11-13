/* NON-MATCHING best attempt: best 99.5%: only s0/s1 swap (handle vs size/q); tried decl order, register, nesting shapes */
#include "symbols.h"

extern char g_9bad78[];
extern int g_9ba7e0[];
extern void *FUN_001a5270(void *, int);
extern void FUN_001a5390(void *, void *);
extern int FUN_00163e40(void);
extern int FUN_0019f560(int);
extern void FUN_0019f5c0(void *, int, int);
extern void FUN_0019f570(int, int, void *);
extern void FUN_0019f280(int, int, int);

/* FUN_00177750 0x177750, 624 bytes */
int FUN_00177750(void)
{
    int n, cnt, i, n2, sz1, sz2;
    register int h;
    unsigned short *p;
    int *q, *a, *b;

    h = FUN_00163e40();
    n = FUN_0019f560(2);
    sz1 = n << 11;
    p = (unsigned short *)FUN_001a5270(g_9bad78, sz1);
    if (p != 0) {
        FUN_0019f5c0(p, 0, sz1 >> 5);
        FUN_0019f570(h, n, p);
        cnt = *p;
        FUN_001a5390(g_9bad78, p);
        n2 = FUN_0019f560(cnt * 12 + 4);
        sz2 = n2 << 11;
        q = (int *)FUN_001a5270(g_9bad78, sz2);
        if (q != 0) {
            FUN_0019f5c0(q, 0, sz2 >> 5);
            FUN_0019f280(h, 0, 1);
            FUN_0019f570(h, n2, q);
            a = q + 2;
            b = q + 3;
            for (i = 0; i < cnt; i++) {
                g_9ba7e0[i * 2 + 1] = a[i * 3];
                g_9ba7e0[i * 2] = b[i * 3];
            }
            FUN_001a5390(g_9bad78, q);
            return h;
        }
        return 0;
    }
    return 0;
}
