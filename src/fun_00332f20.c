#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;   /* f: key config row */

extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartZAlpha(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1ef0[];
extern unsigned char g_3d20c8[];
extern unsigned char g_9cb250[];
extern Col g_3d207c;
extern char g_3d2088[];

/* scene_KeyConfigItemTask 0x332F20, 608 bytes */
/* desc: Item task of the key config screen that draws a row's button, assigned function or vibration setting. */
void scene_KeyConfigItemTask(obj)   /* K&R-style definition: it is passed as a void (*)() item-task callback */
    int *obj;
{
    char *base = g_3d1ef0;
    SelEnt *e;
    int i, y, x, j;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    j = e->id;
    switch (j) {
    case 0:
        gfx_drawUiPart(base + 0x120, x, y);
        break;
    case 1:
        if (e->f == 0) {
            gfx_drawUiPart(base + 0x12c, x, y);
        } else {
            gfx_drawUiPart(base + 0x138, x, y);
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        i = j - 2;
        gfx_drawUiPart(base + g_3d20c8[i] * 12, x, y);
        gfx_drawUiPart(base + 0x1a4, x + 32, y);
        i = e->id - 2;
        gfx_drawUiPart(base + (g_9cb250 + e->f * 9)[i] * 12, x + 64, y);
        break;
    case 10:
        gfx_drawUiPart(base + 0xfc, x, y);
        if (g_9cb258[e->f * 9] != 0) {
            gfx_drawUiPart(base + 0x108, x + 128, y);
        } else {
            gfx_drawUiPart(base + 0x114, x + 128, y);
        }
        break;
    case 12:
        gfx_drawUiPart(base + 0x150, x, y);
        gfx_drawUiPartZAlpha(base + 0x180, x, y, -22488, 160);
        c = (volatile Col *)&g_3d207c;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d2088, x + 96, y, -22488, 160);
        break;
    case 11:
        gfx_drawUiPart(base + 0x144, x, y);
        break;
    }
}
