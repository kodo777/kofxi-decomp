/* NON-MATCHING best attempt: best 91.8%: FPR alloc/schedule only (ours hoists all 4 cvt.s.w before the stores, a in f3; target cvt a,c; store o0,o1,o2,o7; then cvt d,b with d reusing f1, 1 word longer by an mtc1/nop). Parked tier 20261126 (3 attempts), all byte-identical to plain stores: static inline setv(Vtx*,float x,float y,float z) per vertex; dead if(mode==0xffff)goto L; L: between v[1].x and v[1].y (folded away, no block split); one float var reused for a then d (fa=a ... v[1].x=fa; fa=d). Source-level float temps/order seem not to reach the scheduler; next: permuter, or pragma (scheduling/opt_propagation) sweep. */
#include "symbols.h"
#include "camera.h"

typedef struct {
    float x, y, z;
    float pad[4];
} Vtx324;

static inline void setv(Vtx324 *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

/* FUN_00324000 0x324000, 560 bytes */
void FUN_00324000(float *o, short x, short y, short w, short h, short dx, short dy, unsigned short flags, float z, unsigned short mode, int idx)
{
    short px = x - w / 2;
    short py = y - h / 2;
    short b, a, d, c;
    Vtx324 *v = (Vtx324 *)o;
    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_cam.viewLeft;
        py += g_cam.viewTop;
        break;
    case 2:
        px += stage_getParallaxScroll(idx, 0);
        py += stage_getParallaxScroll(idx, 1);
        break;
    }
    if (flags & 1) {
        b = px;
        a = b + dx;
    } else {
        a = px;
        b = a + dx;
    }
    if (flags & 2) {
        d = py;
        c = d + dy;
    } else {
        c = py;
        d = c + dy;
    }
    {
        float fa = a, fc = c, fb;
        v[0].x = fa;
        v[0].y = fc;
        v[0].z = z;
        v[1].x = fa;
        fa = d;
        fb = b;
        v[1].y = fa;
        v[1].z = z;
        v[2].x = fb;
        v[2].y = fc;
        v[2].z = z;
        v[3].x = fb;
        v[3].y = fa;
        v[3].z = z;
    }
}
