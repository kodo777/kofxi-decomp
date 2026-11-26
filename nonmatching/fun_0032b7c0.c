/* NON-MATCHING best attempt: best 91.2%: optsweep pragma schedule off was a red herring (target fills delay slots; with it 40.2%). Win (39.7 -> 91.2): short x/y locals, compound o->x += x / -= x for o-relative cases, globals as o->x = g_cam.viewLeft + x (gives the dsll32/dsra32 16 exactly as target), each branch stores o->x/o->y directly, case source order 0,1,2,3, no pragma. Left: load order (target lhu mode, lh x, lh y, lhu t; ours y,t,x,mode), target does andi 0xffff on mode and tests t with plain beqz (ours the reverse: andi on t), default 'return 4' adds a stray b/nop (try dropping default). Next: unsigned short mode local declared first, t as int/unsigned, local order mode,x,y,t */
#include "symbols.h"
#include "camera.h"

typedef struct { unsigned short a; unsigned short mode; short x; short y; } Arg0;
typedef struct { short x; short y; char pad[0x74]; unsigned char f; } Arg1;

/* FUN_0032b7c0 0x32B7C0, 512 bytes */
int FUN_0032b7c0(Arg0 *p, unsigned char *q)
{
    Arg1 *o = (Arg1 *)q;
    short x = p->x;
    short y = p->y;
    unsigned short t = p->a;
    if (q[628] & 2) {
        switch (p->mode) {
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
