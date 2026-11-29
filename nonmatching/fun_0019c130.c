/* NON-MATCHING best attempt: best 98.8%: hoisting int k = d + e; and passing i + k (for (i = 0, k = d + e; ...) or k = d+e before the loop, same result) stops CW strength-reducing i+(d+e) into a counter (98.1->98.8). Left: d/e param registers swapped (target d=s0,e=s1; ours d=s1,e=s0) and target computes addu s8,s0,s1 after the loop guard (beqz; move s3,zero) while ours computes it before. k = d+e inside the loop body or i+(d+e)/k=i copy re-enables the reduction (98.1); i + d + e is 94% (no reduction of i+d but extra stack spill). Untried: e + d order, k declared at top/other scope, while/do-while with explicit n!=0 guard containing k = d+e */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_001785d0 FUN_001785d0_shared_h
#define FUN_0019f550 FUN_0019f550_shared_h
#define FUN_001a04b0 FUN_001a04b0_shared_h
#include "symbols.h"
#undef FUN_001785d0
#undef FUN_0019f550
#undef FUN_001a04b0

typedef struct {
    int pad0, pad4, pad8;
    int off;
    short w;
    short h;
    unsigned char cnt;
    unsigned char cnt2;
    unsigned short fmt;
    unsigned char pad[2];
} Img;
typedef struct { int *p; unsigned int n; } Out;

extern void FUN_001785d0(Img *a, int b, int c);
extern void FUN_0019f340(Out *a);
extern void FUN_0019f350(int a, int b, int c, int d, int e);
extern void FUN_0019f360(int a, int b, int c, int d);
extern int FUN_0019f550(Out *a);
extern int FUN_001a04b0(void);
extern unsigned int FUN_001230a0(int a);

/* FUN_0019c130 0x19C130, 720 bytes */
int FUN_0019c130(Img *a, Out *b, int c, int d, int e)
{
    int r;
    if (g_9bd578 == 0) {
        int flags;
        int stride;
        int i;
        int k;
        g_9bd578 = 1;
        if (g_9bd4f0 == 0) {
            g_9bd4f0 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 12));
        }
        if (g_9bd4e8 == 0) {
            g_9bd4e8 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 36));
        }
        if (g_9bd4f0 != 0) {
        FUN_001785d0(a, c, 0);
        b->p = (int *)g_9bd4f0;
        b->n = a->cnt * a->cnt2;
        if (a->w == a->h) {
            flags = ((unsigned char *)a)[24] | 0x100;
        } else {
            flags = ((unsigned char *)a)[24] | 0x900;
        }
        switch (a->fmt) {
        case 0:
            stride = a->w * a->h * 2;
            break;
        case 0x10:
            stride = a->w * a->h;
            flags |= 0x500;
            break;
        case 0x100:
            stride = a->w * a->h;
            flags |= 0x700;
            break;
        }
        FUN_0019f340(b);
        for (i = 0, k = d + e; i < b->n; i++) {
            FUN_0019f350(g_9bd4e8 + i * 36, (int)a + a->off + i * stride, flags, a->w, a->h);
            FUN_0019f360(g_9bd4f0 + i * 12, g_9bd4e8 + i * 36, i + k, 0x40800000);
        }
        *(int *)(b->p + 2) = (int)a;
        } else {
            return 0;
        }
    }
    r = 0;
    if (FUN_001230a0(FUN_001a04b0()) < 14) {
        do {
            r = FUN_0019f550(b);
            if (r == -1) {
                r = FUN_0019f550(b);
            }
        } while (r != 1 && FUN_001230a0(FUN_001a04b0()) < 14);
    }
    if (r == 0) {
        return 0;
    }
    if (g_9bd4e8 != 0) {
        pool_freeBlockCoalesce(g_9bd4e8);
        g_9bd4e8 = 0;
    }
    return g_9bd4f0;
}
