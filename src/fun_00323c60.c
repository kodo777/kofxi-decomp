/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_00323c60 FUN_00323c60_shared_h
#include "symbols.h"
#include "camera.h"
#undef FUN_00323c60

typedef struct {
    float x, y, z;
    float u, v;
    unsigned int col;
    unsigned int offset;
} Vtx323c60;
typedef struct {
    float x, y, z;
} Point323c60;

/* FUN_00323c60 0x323C60, 928 bytes */
/* desc: Fills the four vertices of a w x h sprite quad centred on (x, y) at depth z: offset by the camera (mode 1) or the parallax
 * layer (mode 2), mirrored by flags bits 0/1, and rotated about the centre by rot. */
void FUN_00323c60(Vtx323c60 *vtx, short x, short y, float z, short w, short h,
                unsigned short flags, unsigned short mode, int obj, unsigned short rot)
{
    short sx[4];
    short sy[4];
    short unk[8];
    short unkA;
    short px;
    short py;
    int i;
    Vtx323c60 *p;
    Vtx323c60 tmp[4];
    Point323c60 c;
    Point323c60 in;
    int ang[3];
    Point323c60 out;
    int cx;
    int cy;

    px = x - w / 2;
    py = y - h / 2;
    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_cam.viewLeft;
        py += g_cam.viewTop;
        break;
    case 2:
        px += stage_getParallaxScroll(obj, 0);
        py += stage_getParallaxScroll(obj, 1);
        break;
    }
    cx = px + w / 2;
    cy = py + h / 2;
    if (flags & 1) {
        sx[2] = px;
        sx[0] = px + w;
        sx[1] = sx[0];
        sx[3] = sx[2];
    } else {
        sx[0] = px;
        sx[2] = px + w;
        sx[1] = sx[0];
        sx[3] = sx[2];
    }
    if (flags & 2) {
        sy[1] = py;
        sy[0] = py + h;
        sy[2] = sy[0];
        sy[3] = sy[1];
    } else {
        sy[0] = py;
        sy[1] = py + h;
        sy[2] = sy[0];
        sy[3] = sy[1];
    }
    if (rot) {
        p = tmp;
        p->x = sx[0];
        p->y = sy[0];
        p->z = z;
        p++;
        p->x = sx[1];
        p->y = sy[1];
        p->z = z;
        p++;
        p->x = sx[2];
        p->y = sy[2];
        p->z = z;
        p++;
        p->x = sx[3];
        p->y = sy[3];
        p->z = z;
        p = vtx;
        c.x = cx;
        c.y = cy;
        c.z = z;
        for (i = 0; i < 4; i++) {
            in.x = tmp[i].x;
            in.y = tmp[i].y;
            in.z = tmp[i].z;
            ang[0] = 0;
            ang[1] = 0;
            ang[2] = rot / 100.0f;
            math_rotatePointAroundPivot((float *)&c, (float *)&in, ang, (float *)&out);
            p->x = out.x;
            p->y = out.y;
            p->z = z;
            p++;
        }
    } else {
        p = vtx;
        p->x = sx[0];
        p->y = sy[0];
        p->z = z;
        p++;
        p->x = sx[1];
        p->y = sy[1];
        p->z = z;
        p++;
        p->x = sx[2];
        p->y = sy[2];
        p->z = z;
        p++;
        p->x = sx[3];
        p->y = sy[3];
        p->z = z;
    }
}
