#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;   /* f: key config row */

extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1a60[];
extern char g_3d1ac0[];
extern char g_3d1ad8[];
extern char g_3d1ae4[];
extern char g_3d1afc[];
extern Col g_3d1acc;
extern Col g_3d1af0;

/* scene_OptionMenuItemTask 0x331ae0, 448 bytes */
/* desc: Task that draws one entry of the option menu, highlighted when selected. */
void scene_OptionMenuItemTask(int *obj)
{
    SelEnt *e;
    int x, y, w;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    w = 192;
    if (e->id == 7) {
        w = 64;
    }
    if (g_1dde800 == e->id) {
        gfx_drawUiPart(g_3d1ae4, x, y);
        c = (volatile Col *)&g_3d1af0;
        gfx_queueUiQuad(x + 32, y - 16, -22477, w, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPart(g_3d1afc, x + 32 + w, y);
        gfx_drawUiPart(g_3d1a60 + e->id * 12, x, y);
        return;
    } else {
        gfx_drawUiPartAlpha(g_3d1ac0, x, y, 160);
        c = (volatile Col *)&g_3d1acc;
        gfx_queueUiQuad(x + 32, y - 16, -22477, w, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartAlpha(g_3d1ad8, x + 32 + w, y, 160);
    }
    gfx_drawUiPart(g_3d1a60 + e->id * 12, x, y);
}
