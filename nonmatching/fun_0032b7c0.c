/* NON-MATCHING best attempt: best 39.7% (unchanged): retry 3 attempts: short x/y + local unsigned short mode first = 21.4% (sign-extends everywhere, switch order becomes 0,1,3,2); short x/y + compound o->x += x for the o-relative cases = 32.8% (mode local) / 32.3% (switch p->mode); with short locals the switch compare order flips to 1/3 first, with int locals it is 3,2,1,0 as target. Untried: int locals with explicit (short) casts only in global-add expressions, mode as int local */
#include "symbols.h"
#include "camera.h"

typedef struct { unsigned short a; unsigned short mode; short x; short y; } Arg0;
typedef struct { short x; short y; char pad[0x74]; unsigned char f; } Arg1;

/* FUN_0032b7c0 0x32B7C0, 512 bytes */
int FUN_0032b7c0(Arg0 *p, unsigned char *q)
{
    Arg1 *o = (Arg1 *)q;
    int x = p->x;
    int y = p->y;
    unsigned short t = p->a;
    if (q[628] & 2) {
        switch (p->mode) {
        case 3:
            if (o->f & 2) o->x = o->x + x; else o->x = o->x - x;
            if (o->f & 1) y = o->y + y; else y = o->y - y;
            o->y = y;
            break;
        case 2:
            if (t == 0) {
                if (o->f & 2) o->x = g_cam.viewLeft + x; else o->x = g_cam.viewRight - x;
                if (o->f & 1) y = g_cam.viewTop + y; else y = g_cam.viewBottom - y;
            } else {
                if (o->f & 2) o->x = x; else o->x = g_stage.w - x;
                if (!(o->f & 1)) y = g_stage.h - y;
            }
            o->y = y;
            break;
        case 1:
            o->x = o->x + x;
            y = o->y + y;
            o->y = y;
            break;
        case 0:
            if (t != 0) {
                o->x = x;
            } else {
                o->x = g_cam.viewLeft + x;
                y = g_cam.viewTop + y;
            }
            o->y = y;
            break;
        default:
            return 4;
        }
    }
    return 4;
}
