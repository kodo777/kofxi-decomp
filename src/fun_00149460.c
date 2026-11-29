#include "symbols.h"
#include "camera.h"

typedef struct { unsigned short flag; unsigned short mode; unsigned short x; unsigned short y; } P149460;
typedef struct { short x; short y; char pad[0x84]; short ox; short oy; unsigned char fl; } O149460;

/* bullet_cmdSetHomingTarget 0x149460, 640 bytes */
/* desc: Script command that sets the homing target point relative to the margins or the object, according to a mode. */
int bullet_cmdSetHomingTarget(P149460 *p, O149460 *o)
{
    int flag = p->flag;
    int mode = p->mode;
    short dx = p->x * 2;
    short dy = p->y * 2;

    switch (mode) {
    case 0:
        if (flag != 0) {
            o->ox = g_stage.marginLeft + dx;
            o->oy = g_stage.marginBottom - dy;
        } else {
            o->ox = g_cam.marginLeft + dx;
            o->oy = g_cam.marginBottom - dy;
        }
        break;
    case 1:
        o->ox = o->x + dx;
        o->oy = o->y - dy;
        break;
    case 2:
        if (flag != 0) {
            if (o->fl & 2) o->ox = g_stage.marginLeft + dx;
            else o->ox = g_stage.marginRight - dx;
            if (o->fl & 1) o->oy = g_stage.marginTop + dy;
            else o->oy = g_stage.marginBottom - dy;
        } else {
            if (o->fl & 2) o->ox = g_cam.marginLeft + dx;
            else o->ox = g_cam.marginRight - dx;
            if (o->fl & 1) o->oy = g_cam.marginTop + dy;
            else o->oy = g_cam.marginBottom - dy;
        }
        break;
    case 3:
        if (o->fl & 2) o->ox = o->x + dx;
        else o->ox = o->x - dx;
        if (o->fl & 1) o->oy = o->y + dy;
        else o->oy = o->y - dy;
        break;
    }
    return 4;
}
