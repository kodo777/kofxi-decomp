/* NON-MATCHING best attempt: best 91.8%: integer part matches (short px/py with px += call works: short-return FUN_00151af0 needs short px, int px adds a sext). Only FPR allocation differs: target a,d share f1 (cvt a,c; store o0,o1,o2,o7; cvt d,b), ours puts a in f3 so cvt d hoists. Tried (pass 3, batch retry): Vtx struct {x,y,z,pad[4]} view, float temps fa,fc assigned before stores and fd,fb after o[7] (declared a,c,d,b): byte-identical output to plain stores. Untried: inline helper/macro per vertex, chained o[0]=o[7]=a, permuter. */
#include "symbols.h"
#include "camera.h"

typedef struct {
    float x, y, z;
    float pad[4];
} Vtx324;

/* FUN_00324000 0x324000, 560 bytes */
void FUN_00324000(float *o, short x, short y, short w, short h, short dx, short dy, unsigned short flags, float z, unsigned short mode, int idx)
{
    short px = x - w / 2;
    short py = y - h / 2;
    short b, a, d, c;
    float fa, fc, fd, fb;
    Vtx324 *v = (Vtx324 *)o;
    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_cam.viewLeft;
        py += g_cam.viewTop;
        break;
    case 2:
        px += FUN_00151af0(idx, 0);
        py += FUN_00151af0(idx, 1);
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
    fa = a;
    fc = c;
    v[0].x = fa;
    v[0].y = fc;
    v[0].z = z;
    v[1].x = fa;
    fd = d;
    fb = b;
    v[1].y = fd;
    v[1].z = z;
    v[2].x = fb;
    v[2].y = fc;
    v[2].z = z;
    v[3].x = fb;
    v[3].y = fd;
    v[3].z = z;
}
