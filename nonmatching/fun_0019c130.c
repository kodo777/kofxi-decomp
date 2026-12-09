/* NON-MATCHING best attempt: best 98.8%: hoisting int k = d + e; and passing i + k (for (i = 0, k = d + e; ...) or k = d+e before the loop, same result) stops CW strength-reducing i+(d+e) into a counter (98.1->98.8). Left: d/e param registers swapped (target d=s0,e=s1; ours d=s1,e=s0) and target computes addu s8,s0,s1 after the loop guard (beqz; move s3,zero) while ours computes it before. k = d+e inside the loop body or i+(d+e)/k=i copy re-enables the reduction (98.1); i + d + e is 94% (no reduction of i+d but extra stack spill). Untried: e + d order, k declared at top/other scope, while/do-while with explicit n!=0 guard containing k = d+e */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_loadImagePalette FUN_001785d0_shared_h
#define gfx_pollTextureLoadStub FUN_0019f550_shared_h
#define sys_getFrameElapsedMs FUN_001a04b0_shared_h
#include "symbols.h"
#undef gfx_loadImagePalette
#undef gfx_pollTextureLoadStub
#undef sys_getFrameElapsedMs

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

extern void gfx_loadImagePalette(Img *a, int b, int c);
extern void gfx_bindTextureStub(Out *a);
extern void gfx_setTextureInfoStub(int a, int b, int c, int d, int e);
extern void gfx_loadTextureStub(int a, int b, int c, int d);
extern int gfx_pollTextureLoadStub(Out *a);
extern int sys_getFrameElapsedMs(void);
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
        gfx_loadImagePalette(a, c, 0);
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
        gfx_bindTextureStub(b);
        for (i = 0, k = d + e; i < b->n; i++) {
            gfx_setTextureInfoStub(g_9bd4e8 + i * 36, (int)a + a->off + i * stride, flags, a->w, a->h);
            gfx_loadTextureStub(g_9bd4f0 + i * 12, g_9bd4e8 + i * 36, i + k, 0x40800000);
        }
        *(int *)(b->p + 2) = (int)a;
        } else {
            return 0;
        }
    }
    r = 0;
    if (FUN_001230a0(sys_getFrameElapsedMs()) < 14) {
        do {
            r = gfx_pollTextureLoadStub(b);
            if (r == -1) {
                r = gfx_pollTextureLoadStub(b);
            }
        } while (r != 1 && FUN_001230a0(sys_getFrameElapsedMs()) < 14);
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
