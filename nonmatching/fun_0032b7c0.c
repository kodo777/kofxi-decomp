/* NON-MATCHING best attempt: best 39.7%: switch on mode (case order 3,2,1,0), int x/y locals; target keeps short-typed x/y with dsll32/dsra32 only in global-add cases and loads mode first (lhu a3,2(a0)); short locals gave 25%, if-chain 11.7%, volatile struct worse */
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
