/* NON-MATCHING best attempt: best 99.3%: branch layout already matches the D rule (beqzl to the 2d else-part with move a3,zero moved: one predecessor, rule 2 moved case, correct), so the remaining difference breaks no part of the delay-slot rule: pure register allocation in the 2d (else) loop only: target i=a3, limit n-8=a2, walker t0, indexed ptr a2 (a0/a1 skipped as if live) vs ours a2/a0/a1/a0; 3d loop matches. Tried 2026-12-11: one shared int i for both loops (no change), if(g==0) 2d-first (70.5%, bnezl), 2d loop as static inline helper (both param orders, no change), float ox/oy locals hoisted (86.2%), #pragma opt_lifetimes off (no change). Earlier: i decl order, per-branch vars, register, pointer-walk vs indexed out. Permuter candidate */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_beginPrimStub FUN_0019f3b0_shared_h
#define gfx_endPrimStub FUN_0019f3d0_shared_h
#define gfx_drawPolygonVertsStub FUN_0019f440_shared_h
#define gfx_drawPolygonVerts2dStub FUN_0019f460_shared_h
#include "symbols.h"
#undef gfx_beginPrimStub
#undef gfx_endPrimStub
#undef gfx_drawPolygonVertsStub
#undef gfx_drawPolygonVerts2dStub
#include "camera.h"

extern unsigned char g_1d11500;
extern long fptodp(float f);
extern void gfx_beginPrimStub(long d, int a, int b);
extern void gfx_endPrimStub(void);
extern void gfx_drawPolygonVertsStub(float *p, int n);
extern void gfx_drawPolygonVerts2dStub(float *p, long d, int n);

/* FUN_00304290 0x304290, 1104 bytes */
void FUN_00304290(int a, int b, float *pts, int n, float f, float z)
{
    float buf2[48];
    float buf[32];
    gfx_beginPrimStub(fptodp(f), a, b);
    if (g_1d11500 != 0) {
        register int i;
        for (i = 0; i < n; i++) {
            buf2[i * 3] = pts[0] - g_cam.viewLeft;
            buf2[i * 3 + 1] = 480.0f - (pts[1] - g_cam.viewTop);
            buf2[i * 3 + 2] = z;
            pts += 2;
        }
        gfx_drawPolygonVertsStub(buf2, n);
    } else {
        int j;
        for (j = 0; j < n; j++) {
            buf[j * 2] = pts[0] - g_cam.viewLeft;
            buf[j * 2 + 1] = pts[1] - g_cam.viewTop;
            pts += 2;
        }
        gfx_drawPolygonVerts2dStub(buf, fptodp(z), n);
    }
    gfx_endPrimStub();
}
