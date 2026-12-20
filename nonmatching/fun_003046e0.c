/* NON-MATCHING best attempt: no gain: register keyword on i/j, register pointer form for else loop all keep 99.3% or worse (95.4%); else-loop regs remain a0/a2/a1 vs target a2/a3/t0. */
/* NON-MATCHING best attempt: no new gain: all 24 declaration permutations of j/i/buf2/buf, for increment/!=/greater, while, do-while and explicit P2 pointer loop all stay 99.3% (1104/1104). */
/* NON-MATCHING best attempt: no new gain: conv2/conv3 helper inlining (both/one side) and buf/buf2 declaration swap all stay 99.3%. */
/* NON-MATCHING best attempt: best 99.3%: else-loop regs still shifted (target i a3/limit a2/ptr t0 => a0,a1 busy across the else loop in target; ours i a1-a2/limit a0/ptr a1-a2). Parked retry 2026-12-15 tried: both loops inline with shared i (i a1, 99.3%), separate j declared before i for else loop (99.3%, unchanged), P2 *d=buf non-walking alias in else (93.6%, d lives across call -> s regs), float *p3/p2 = buf2/buf assigned after begin call (94.1%, not rematerialised), #pragma opt_common_subs off (42.0%), opt_dead_assignments off (99.0%, f-reg swap). colorsolve: no findings. Not tried: buf/buf2 decl swap, register keyword, finding what two values sit in a0/a1 across the target's else loop. */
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
    int j;
    int i;
    P3 buf2[16];
    P2 buf[16];
    gfx_beginPrimStub(fptodp(f), a, b);
    if (g_1d11500 != 0) {
        for (i = 0; i < n; i++) {
            buf2[i].x = pts->x - g_cam.viewLeft;
            buf2[i].y = 480.0f - (pts->y - g_cam.viewTop);
            buf2[i].z = z;
            pts++;
        }
        gfx_drawPrimVertsStub((float *)buf2, n);
    } else {
        for (j = 0; j < n; j++) {
            buf[j].x = pts->x - g_cam.viewLeft;
            buf[j].y = pts->y - g_cam.viewTop;
            pts++;
        }
        gfx_drawPrimVerts2dStub((float *)buf, fptodp(z), n);
    }
    gfx_endPrimStub();
}
