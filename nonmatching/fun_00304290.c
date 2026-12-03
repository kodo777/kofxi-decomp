/* NON-MATCHING best attempt: best 99.3%: only register allocation differs (loop counter a1 vs target a3, temps a2/a0 vs t0/a2); tried i decl order, per-branch vars, register, pointer-walk vs indexed out */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_0019f3b0 FUN_0019f3b0_shared_h
#define FUN_0019f3d0 FUN_0019f3d0_shared_h
#define gfx_drawPolygonVertsStub FUN_0019f440_shared_h
#define gfx_drawPolygonVerts2dStub FUN_0019f460_shared_h
#include "symbols.h"
#undef FUN_0019f3b0
#undef FUN_0019f3d0
#undef gfx_drawPolygonVertsStub
#undef gfx_drawPolygonVerts2dStub
#include "camera.h"

extern unsigned char g_1d11500;
extern long fptodp(float f);
extern void FUN_0019f3b0(long d, int a, int b);
extern void FUN_0019f3d0(void);
extern void gfx_drawPolygonVertsStub(float *p, int n);
extern void gfx_drawPolygonVerts2dStub(float *p, long d, int n);

/* FUN_00304290 0x304290, 1104 bytes */
void FUN_00304290(int a, int b, float *pts, int n, float f, float z)
{
    float buf2[48];
    float buf[32];
    FUN_0019f3b0(fptodp(f), a, b);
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
    FUN_0019f3d0();
}
