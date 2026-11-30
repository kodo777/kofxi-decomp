#include "symbols.h"
#include "camera.h"

typedef struct S181 {
    short x;
    char pad[0x16];
    int v18;
    char pad2[0x70];
    unsigned char f8c;
} S181;

/* actor_branchCondHitCamEdge 0x181E70, 208 bytes */
/* desc: Succeeds when the actor reaches the camera margin in its movement direction, clamping it and stopping horizontal speed. */
int actor_branchCondHitCamEdge(S181 *p)
{
    int a = p->v18;
    char dir;
    unsigned char f;
    if (a <= 0) {
        dir = -1;
    } else {
        dir = 1;
    }
    f = p->f8c;
    if (f & 2) {
        dir = -dir;
    }
    if ((f & 0x80) && a != 0) {
        dir = -dir;
    }
    if (dir < 0) {
        if (p->x >= g_cam.marginRight) {
            p->x = g_cam.marginRight;
            p->v18 = 0;
            return 1;
        }
    } else {
        if (p->x <= g_cam.marginLeft) {
            p->x = g_cam.marginLeft;
            p->v18 = 0;
            return 1;
        }
    }
    return 0;
}
