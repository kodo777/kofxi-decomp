#include "symbols.h"
#include "camera.h"

typedef struct {
    unsigned short a, mode, dx, dy;
} Cmd1455e0;

typedef struct {
    short x, y;
    char pad0[0x44];
    int v48, v4c;
    char pad1[0x3c];
    unsigned char f8c;
    char pad2[0x3ab];
    unsigned char f438;
} Obj1455e0;

/* bullet_cmdSetScreenPos 0x1455E0, 640 bytes */
/* desc: Script command that, on a step's first frame, places or offsets the object relative to the stage or camera margins,
 * optionally by facing. */
int bullet_cmdSetScreenPos(Cmd1455e0 *c, Obj1455e0 *o)
{
    int a = c->a;
    unsigned short mode = c->mode;
    int dx = (short)(c->dx * 2);
    int dy = (short)(c->dy * 2);

    if (o->f438 & 2) {
        switch (mode) {
        case 0:
            if (a != 0) {
                o->x = g_stage.marginLeft + (short)dx;
                o->y = g_stage.marginBottom - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            } else {
                o->x = g_cam.marginLeft + (short)dx;
                o->y = g_cam.marginBottom - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            }
            break;
        case 1:
            o->x = o->x + dx;
            o->y = o->y - dy;
            break;
        case 2:
            if (a != 0) {
                if (o->f8c & 2)
                    o->x = g_stage.marginLeft + (short)dx;
                else
                    o->x = g_stage.marginRight - (short)dx;
                if (o->f8c & 1)
                    o->y = g_stage.marginTop + (short)dy;
                else
                    o->y = g_stage.marginBottom - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            } else {
                if (o->f8c & 2)
                    o->x = g_cam.marginLeft + (short)dx;
                else
                    o->x = g_cam.marginRight - (short)dx;
                if (o->f8c & 1)
                    o->y = g_cam.marginTop + (short)dy;
                else
                    o->y = g_cam.marginBottom - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            }
            break;
        case 3:
            if (o->f8c & 2)
                o->x = o->x + dx;
            else
                o->x = o->x - dx;
            if (o->f8c & 1)
                o->y = o->y + dy;
            else
                o->y = o->y - dy;
            break;
        }
    }
    return 4;
}
