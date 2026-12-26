#include "symbols.h"
#include "camera.h"

/* a textured vertex (28 bytes) */
typedef struct {
    float x, y, z;
    float u, v;
    unsigned int col;
    unsigned int offset;
} Vtx324000;

/* FUN_00324000 0x324000, 560 bytes */
/* desc: Sets the 4 corner positions of a w x h sprite quad centred on (x, y) (size dw x dh, flipped by flags bits 0/1), relative to the
 * screen, the camera view (mode 1) or object obj's parallax scroll (mode 2). */
void FUN_00324000(float *vtx, short x, short y, short w, short h, short dw, short dh, unsigned short flags, float z,
                  unsigned short mode, int obj)
{
    short sx[4];
    short sy[4];
    short unused[8];
    Vtx324000 *p;
    short unusedA;
    short px;
    short py;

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
    if (flags & 1) {
        sx[2] = px;
        sx[0] = px + dw;
        sx[1] = sx[0];
        sx[3] = sx[2];
    } else {
        sx[0] = px;
        sx[2] = px + dw;
        sx[1] = sx[0];
        sx[3] = sx[2];
    }
    if (flags & 2) {
        sy[1] = py;
        sy[0] = py + dh;
        sy[2] = sy[0];
        sy[3] = sy[1];
    } else {
        sy[0] = py;
        sy[1] = py + dh;
        sy[2] = sy[0];
        sy[3] = sy[1];
    }
    p = (Vtx324000 *)vtx;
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
