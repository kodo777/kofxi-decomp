#include "symbols.h"
#include "camera.h"

extern short *actor_getOwnerActor(void *obj);
extern short *side_getPointActor(int p);

typedef struct { short x, y; char pad[0x44]; int ox, oy; char pad2[0x3c]; unsigned char fl; char pad3[0x4f]; int p; } O;

/* bullet_cmdSetPositionByMode 0x145900, 656 bytes */
/* desc: Script command that on the first frame repositions each axis by a selected mode (owner, actor, edge offset or mirrored)
 * and zeroes its offset. */
int bullet_cmdSetPositionByMode(short *a, O *o)
{
    short t = a[2];
    short b = a[3];
    if (*((unsigned char *)o + 0x438) & 2) {
        switch (t) {
        case 0:
            break;
        case 1:
            o->x = *actor_getOwnerActor(o);
            o->ox = 0;
            break;
        case 2:
            o->x = *side_getPointActor(o->p);
            o->ox = 0;
            break;
        case 3: {
            short *q = actor_getOwnerActor(o);
            if (o->fl & 2) {
                o->x = o->x + (short)(672 - q[1]);
            } else {
                o->x = o->x - (short)(672 - q[1]);
            }
            o->ox = 0;
            break;
        }
        case 4: {
            short h = (g_stage.marginRight - g_stage.marginLeft) / 2;
            o->x = h + (short)(h - o->x);
            o->ox = 0;
            break;
        }
        }
        switch (b) {
        case 0:
            break;
        case 1:
            o->y = actor_getOwnerActor(o)[1];
            o->oy = 0;
            break;
        case 2:
            o->y = side_getPointActor(o->p)[1];
            o->oy = 0;
            break;
        case 3: {
            short *q = actor_getOwnerActor(o);
            if (((unsigned char *)q)[0x8c] & 2) {
                o->y = o->y + (short)(q[0] - g_cam.viewLeft);
            } else {
                o->y = o->y + (short)(g_cam.viewRight - q[0]);
            }
            o->oy = 0;
            break;
        }
        case 4: {
            short h = (g_stage.marginBottom - g_stage.marginTop) / 2;
            o->y = h + (short)(h - o->y);
            o->oy = 0;
            break;
        }
        }
    }
    return 4;
}
