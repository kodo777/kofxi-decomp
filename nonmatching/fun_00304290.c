/* NON-MATCHING best attempt: no new gain beyond 99.3%: explicit loop register behavior not reproduced; rechecked target else-loop uses a2/a3/t0 with a0/a1 free. */
/* NON-MATCHING best attempt: best 99.3%: unchanged, register allocation in the 2d (else) unrolled loop only (target j=a3, limit=a2, walker t0, so a0/a1 look busy; ours a2/a0/a1). colorsolve: no colour-before findings. Tried 2026-12-15: #pragma opt_common_subs off (42.0%, 1488 bytes), opt_dead_assignments off (99.0%), pts[j*2] indexing instead of pts+=2 (95.7%), register int j, pts+=2 in the for increment, float buf[16][2] with buf[j][0] (all 99.3%, no change). The target probably has a value live through the 2d loop in a0/a1 that the C does not have yet */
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
    float buf[16][2];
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
        register int j;
        for (j = 0; j < n; j++, pts += 2) {
            buf[j][0] = pts[0] - g_cam.viewLeft;
            buf[j][1] = pts[1] - g_cam.viewTop;
        }
        gfx_drawPolygonVerts2dStub(buf[0], fptodp(z), n);
    }
    gfx_endPrimStub();
}
