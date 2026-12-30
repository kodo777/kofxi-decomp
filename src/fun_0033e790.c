#include "symbols.h"

extern unsigned short g_3d37b0[][6];
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);
extern void gfx_drawUiPartSized(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

typedef struct SlideEnt {
    signed char type, state;
    short x, y;
    int pad8, f0c, pad10, f14, f18;
} SlideEnt;

/* scene_GalleryItemTask 0x33E790, 688 bytes */
/* desc: Task for a gallery menu button that slides in, draws highlighted when selected and slides out. */
void scene_GalleryItemTask(int *arg)
{
    SlideEnt *e = (SlideEnt *)arg[4];
    int x = e->x;
    int y = e->y;
    int w;
    unsigned short *p;

    switch (e->state) {
    case 0:
        if (e->f0c == 0) {
            x += e->f14;
            if (x >= e->f18) {
                x = e->f18;
                e->state++;
            }
        } else {
            x -= e->f14;
            if (x <= e->f18) {
                x = e->f18;
                e->state++;
                if (e->type == 3)
                    g_1dde810 |= 2;
            }
        }
        break;
    case 1:
        if (g_1dde818 >= 3)
            e->state++;
        break;
    case 2:
        if (e->f0c == 0) {
            x -= 48;
            if (x < -287) {
                g_1dde810 |= 2;
                task_destroy(arg);
                return;
            }
        } else {
            x += 48;
            if (x > 640) {
                g_1dde810 |= 2;
                task_destroy(arg);
                return;
            }
        }
        break;
    }
    e->x = x;
    e->y = y;
    w = 192;
    if (e->type == 3)
        w = 64;
    if (g_1dde800 == e->type) {
        gfx_drawUiPart(g_3d37b0[7], x, y);
        gfx_drawUiPartSized(g_3d37b0[8], x + 32, y, w, 32);
        gfx_drawUiPart(g_3d37b0[9], x + 32 + w, y);
        gfx_drawUiPart(g_3d37b0[e->type], x, y);
    } else {
        gfx_drawUiPartAlpha(g_3d37b0[4], x, y, 160);
        p = g_3d37b0[5];
        gfx_queueUiQuad(x + 32, y - 16, -22477, w, 32, p[0], p[1], p[2], p[3], 160, 0, 1);
        gfx_drawUiPartAlpha(g_3d37b0[6], x + 32 + w, y, 160);
        gfx_drawUiPart(g_3d37b0[e->type], x, y);
    }
}
