/* NON-MATCHING best attempt: best 99.4%: saved-reg assignment of params (target s4=a1,s3=a3,s2=a0; ours always s4=a0,s3=a1,s2=a3) unaffected by: a0++ int* walk, local copy of a0, store order, early return. 'if (v) {...; return v;} return 0;' gets target beqzl+v0=zero but tail temps then a1/a0 vs a0/v1 (93.8%). Register-only: permuter */
/* NON-MATCHING best attempt: best 99.4%: only saved-reg assignment differs (target s4=a1,s3=a3,s2=a0; ours s4=a0,s3=a1,s2=a3) and v0=zero vs s1 at ret; tried early return, if/return 0, struct arg, result var */
#include "symbols.h"

typedef struct T1985d0 { char pad[0x10]; char *p; } T1985d0;

extern char s_3de988[];
extern void *FUN_001a5270(void *, unsigned);
extern void FUN_001986e0(void);
extern T1985d0 *task_create(void *fn, char *name, int a, int b, int c);
extern void *FUN_0019f5c0(void *p, int v, int n);

/* FUN_001985d0 0x1985D0, 224 bytes */
typedef struct H1985d0 { int sz; char data[1]; } H1985d0;
void *FUN_001985d0(H1985d0 *a0, int a1, void *a2, int a3)
{
    int s0 = a0->sz;
    unsigned n = (s0 + 32) & ~31;
    void *v = FUN_001a5270(a2, n);
    if (v) {
        char *p;
        g_9bd4b0 = 0;
        FUN_0019f5c0(v, 0, n >> 5);
        p = task_create(FUN_001986e0, s_3de988, 255, 28, 0)->p;
        p[0] = 0;
        *(int *)(p + 4) = s0;
        *(char **)(p + 8) = a0->data;
        *(void **)(p + 12) = v;
        *(int *)(p + 16) = a1;
        *(int *)(p + 24) = a3;
        g_9baf65 = 0;
    }
    return v;
}
