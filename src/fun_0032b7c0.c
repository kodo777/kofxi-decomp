#include "symbols.h"
#include "camera.h"

#pragma opt_repositioncode on

typedef struct { unsigned short a; unsigned short mode; short x; short y; } Arg0;
typedef struct { short x; short y; char pad[0x74]; unsigned char f; } Arg1;

/* obj_scriptOpSetPos 0x32B7C0, 512 bytes */
/* desc: Script opcode that sets or offsets the object's position (screen or stage relative, optionally mirrored by its flip flags)
 * and ends the step. */
int obj_scriptOpSetPos(Arg0 *p, unsigned char *q)
{
    Arg1 *o = (Arg1 *)q;
    int t = p->a;
    unsigned short mode = p->mode;
    short x = p->x;
    short y = p->y;
    if (q[628] & 2) {
        switch (mode) {
        case 0:
            if (t != 0) {
                o->x = x;
                o->y = y;
            } else {
                o->x = g_cam.viewLeft + x;
                o->y = g_cam.viewTop + y;
            }
            break;
        case 1:
            o->x += x;
            o->y += y;
            break;
        case 2:
            if (t != 0) {
                if (o->f & 2) o->x = x; else o->x = g_stage.w - x;
                if (o->f & 1) o->y = y; else o->y = g_stage.h - y;
            } else {
                if (o->f & 2) o->x = g_cam.viewLeft + x; else o->x = g_cam.viewRight - x;
                if (o->f & 1) o->y = g_cam.viewTop + y; else o->y = g_cam.viewBottom - y;
            }
            break;
        case 3:
            if (o->f & 2) o->x += x; else o->x -= x;
            if (o->f & 1) o->y += y; else o->y -= y;
            break;
        default:
            return 4;
        }
    }
    return 4;
}
