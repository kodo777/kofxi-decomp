/* NON-MATCHING best attempt: best ~85%: control flow matches; differs in reg alloc (flags/stride s6/s7 vs s7/s8) and compiler strength-reduces i+(d+e) into a running counter while target keeps invariant s8=d+e plus i. Tried o1 local, d+e+i, i*36 indexing, switch/if order */
#include "symbols.h"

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
        unsigned int i;
        int o2, o3;
        g_9bd578 = 1;
        if (g_9bd4f0 == 0) {
            g_9bd4f0 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 12));
        }
        if (g_9bd4e8 == 0) {
            g_9bd4e8 = heap_allocFirstFit64(a->cnt2 * (a->cnt * 36));
        }
        if (g_9bd4f0 == 0) {
            return 0;
        }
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
        i = 0;
        if (b->n != 0) {
            do {
                FUN_0019f350(g_9bd4e8 + i * 36, (int)a + a->off + i * stride, flags, a->w, a->h);
                FUN_0019f360(g_9bd4f0 + i * 12, g_9bd4e8 + i * 36, i + (d + e), 0x40800000);
                i++;
            } while (i < b->n);
        }
        *(int *)(b->p + 2) = (int)a;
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
