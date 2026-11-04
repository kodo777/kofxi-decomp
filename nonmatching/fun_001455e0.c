/* NON-MATCHING best attempt: best 94.2%: only prologue load order (target loads dy,lbu438,a,mode,dx) and switch compare (target beq+nop with one andi of mode, ours beql with andi in delay slot) differ; tried local decl orders, short vs int dx/dy with (short) casts at use, c->mode direct vs ushort local, duplicated v48/v4c stores in case 2 */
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

/* FUN_001455e0 0x1455E0, 640 bytes */
int FUN_001455e0(Cmd1455e0 *c, Obj1455e0 *o)
{
    int dy = (short)(c->dy * 2);
    unsigned short a = c->a;
    unsigned short mode = c->mode;
    int dx = (short)(c->dx * 2);

    if (o->f438 & 2) {
        switch (mode) {
        case 0:
            if (a != 0) {
                o->x = g_92f11c + (short)dx;
                o->y = g_92f11a - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            } else {
                o->x = g_9bdb1c + (short)dx;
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
                    o->x = g_92f11c + (short)dx;
                else
                    o->x = g_92f11e - (short)dx;
                if (o->f8c & 1)
                    o->y = g_92f118 + (short)dy;
                else
                    o->y = g_92f11a - (short)dy;
                o->v48 = 0;
                o->v4c = 0;
            } else {
                if (o->f8c & 2)
                    o->x = g_9bdb1c + (short)dx;
                else
                    o->x = g_9bdb1e - (short)dx;
                if (o->f8c & 1)
                    o->y = g_9bdb18 + (short)dy;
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
