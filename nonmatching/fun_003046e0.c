/* NON-MATCHING best attempt: best 99.3%: same else-loop regalloc shift (target i a3/limit a2/ptr t0, ours i a1-a2/limit a0/ptr a1-a2). Parked retry 2026-11-27 tried: inverted if (g==0 first: 70.6%, layout flips), else loop inline with shared function-scope i (i a1), per-element static inline cv(&buf[i],pts) (no change), indexed pts[i] (95.6%, new induction ptr), explicit P2 *d=buf pointer walk (95.4%), both branches as static inlines conv3/conv2 (99.3%, unchanged). Not tried: buf/buf2 declaration swap, register keyword, pragma sweep. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_beginPrimStub FUN_0019f3b0_shared_h
#define gfx_drawPrimVerts2dStub FUN_0019f3c0_shared_h
#define gfx_endPrimStub FUN_0019f3d0_shared_h
#define gfx_drawPrimVertsStub FUN_0019f410_shared_h
#include "symbols.h"
#undef gfx_beginPrimStub
#undef gfx_drawPrimVerts2dStub
#undef gfx_endPrimStub
#undef gfx_drawPrimVertsStub
#include "camera.h"

extern unsigned char g_1d11500;
extern long fptodp(float f);
extern void gfx_beginPrimStub(long d, int a, int b);
extern void gfx_endPrimStub(void);
extern void gfx_drawPrimVertsStub(float *p, int n);
extern void gfx_drawPrimVerts2dStub(float *p, long d, int n);

/* FUN_003046e0 0x3046E0, 1104 bytes */
typedef struct P2 { float x, y; } P2;
typedef struct P3 { float x, y, z; } P3;

static inline void conv3(P2 *s, int n, P3 *d, float z)
{
    int i;
    for (i = 0; i < n; i++) {
        d[i].x = s->x - g_cam.viewLeft;
        d[i].y = 480.0f - (s->y - g_cam.viewTop);
        d[i].z = z;
        s++;
    }
}

static inline void conv2(P2 *s, int n, P2 *d)
{
    int i;
    for (i = 0; i < n; i++) {
        d[i].x = s->x - g_cam.viewLeft;
        d[i].y = s->y - g_cam.viewTop;
        s++;
    }
}

void FUN_003046e0(int a, int b, P2 *pts, int n, float f, float z)
{
    int i;
    P3 buf2[16];
    P2 buf[16];
    gfx_beginPrimStub(fptodp(f), a, b);
    if (g_1d11500 != 0) {
        conv3(pts, n, buf2, z);
        gfx_drawPrimVertsStub((float *)buf2, n);
    } else {
        conv2(pts, n, buf);
        gfx_drawPrimVerts2dStub((float *)buf, fptodp(z), n);
    }
    gfx_endPrimStub();
}
