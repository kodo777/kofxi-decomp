#include "symbols.h"
#include "camera.h"

typedef struct { unsigned short a, mode, dx, dy; } P149;
typedef struct { short x, y; char pad[0x44]; int v48, v4c; char pad2[0x3c]; unsigned char fl; } Q149;

/* bullet_cmdPlaceOnScreen 0x149B20, 624 bytes */
/* desc: Script command that places or offsets the object relative to the stage or camera margins, optionally by its flip bits. */
int bullet_cmdPlaceOnScreen(P149 *p, Q149 *q)
{
    int a = p->a;
    int dx = (short)(p->dx * 2);
    int dy = (short)(p->dy * 2);
    switch (p->mode) {
    case 0:
        if (a != 0) {
            q->x = g_stage.marginLeft + (short)dx;
            q->y = g_stage.marginBottom - (short)dy;
            q->v48 = 0;
            q->v4c = 0;
        } else {
            q->x = g_cam.marginLeft + (short)dx;
            q->y = g_cam.marginBottom - (short)dy;
            q->v48 = 0;
            q->v4c = 0;
        }
        break;
    case 1:
        q->x = q->x + dx;
        q->y = q->y - dy;
        break;
    case 2:
        if (a != 0) {
            if (q->fl & 2) q->x = g_stage.marginLeft + (short)dx; else q->x = g_stage.marginRight - (short)dx;
            if (q->fl & 1) q->y = g_stage.marginTop + (short)dy; else q->y = g_stage.marginBottom - (short)dy;
            q->v48 = 0;
            q->v4c = 0;
        } else {
            if (q->fl & 2) q->x = g_cam.marginLeft + (short)dx; else q->x = g_cam.marginRight - (short)dx;
            if (q->fl & 1) q->y = g_cam.marginTop + (short)dy; else q->y = g_cam.marginBottom - (short)dy;
            q->v48 = 0;
            q->v4c = 0;
        }
        break;
    case 3:
        if (q->fl & 2) q->x = q->x + dx; else q->x = q->x - dx;
        if (q->fl & 1) q->y = q->y + dy; else q->y = q->y - dy;
        break;
    }
    return 4;
}
