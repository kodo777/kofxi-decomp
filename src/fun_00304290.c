/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_beginPrimStub gfx_beginPrimStub_shared_h
#define gfx_endPrimStub gfx_endPrimStub_shared_h
#define gfx_drawPolygonVertsStub gfx_drawPolygonVertsStub_shared_h
#define gfx_drawPolygonVerts2dStub gfx_drawPolygonVerts2dStub_shared_h
#define g_1d11500 g_1d11500_shared_h
#include "symbols.h"
#include "camera.h"
#undef gfx_beginPrimStub
#undef gfx_endPrimStub
#undef gfx_drawPolygonVertsStub
#undef gfx_drawPolygonVerts2dStub
#undef g_1d11500

typedef struct { float x; float y; float z; } Njspoint3304290;
typedef struct { float x; float y; } Njspoint2304290;
void gfx_beginPrimStub();
void gfx_endPrimStub(void);
void gfx_drawPolygonVertsStub(Njspoint3304290 *p, int n);
void gfx_drawPolygonVerts2dStub();
extern unsigned char g_1d11500;
void FUN_00304290(unsigned int col, int a, float *pts, int n, float w, float z);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* FUN_00304290 0x304290, 1104 bytes */
void FUN_00304290(unsigned int col, int a, float *pts, int n, float w, float z)
{
    Njspoint3304290 p3[16];
    Njspoint2304290 p2[16];
    Njspoint2304290 *p;
    int i;
    gfx_beginPrimStub(w, col, a);
    if (g_1d11500) {
        p = (Njspoint2304290 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - ((float)g_cam.viewLeft);
            p3[i].y = 480.0f - (p->y - ((float)g_cam.viewTop));
            p3[i].z = z;
            p++;
        }

        gfx_drawPolygonVertsStub(p3, n);
    } else {
        p = (Njspoint2304290 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - ((float)g_cam.viewLeft);
            p2[i].y = p->y - ((float)g_cam.viewTop);
            p++;
        }

        gfx_drawPolygonVerts2dStub(p2, z, n);
    }
    gfx_endPrimStub();
}
