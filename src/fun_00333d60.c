#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;   /* f: key config row */

extern void menu_updateItemExit(void *);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartZAlpha(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern UiPart g_3d1b10[];
extern unsigned char g_3d1e58[];
extern unsigned char g_3d1e68[];
extern char g_3d1ce4[];
extern Col g_3d1cf0;
extern char g_3d1cfc[];
extern unsigned char g_35e068;
extern unsigned char g_3d1e68[];

/* scene_SoundSettingsItemTask 0x333D60, 1040 bytes */
/* desc: Task that draws one row of the sound settings screen with its current value. */
void scene_SoundSettingsItemTask(int *obj)
{
    char *base = (char *)g_3d1b10;
    SelEnt *e;
    int x, y;
    volatile Col *c;

    menu_updateItemExit(obj);
    e = (SelEnt *)obj[4];
    x = e->x;
    y = e->y;
    switch (e->id) {
    case 0:
        gfx_drawUiPart(base + 504, x, y);
        break;
    case 1:
        gfx_drawUiPart(base + 516, x - 128, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_9cb268) {
            gfx_drawUiPart(base + 564, x + 32, y);
        } else {
            gfx_drawUiPart(base + 576, x + 32, y);
        }
        break;
    case 2:
        gfx_drawUiPart(base + 588, x - 64, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_9cb269) {
            gfx_drawUiPart(base + 600, x + 32, y);
        } else {
            gfx_drawUiPart(base + 612, x + 32, y);
        }
        break;
    case 3:
        gfx_drawUiPart(base + 528, x - 160, y);
        gfx_drawUiPart(base + 96, x, y);
        gfx_drawUiPart(base + g_3d1e58[g_9cb26a] * 12, x + 32, y);
        break;
    case 4:
        gfx_drawUiPart(base + 540, x - 128, y);
        gfx_drawUiPart(base + 96, x, y);
        gfx_drawUiPart(base + g_3d1e58[(unsigned char)g_9cb26b] * 12, x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(base + 552, x - 160, y);
        gfx_drawUiPart(base + 96, x, y);
        if (g_1dde7f8 != g_35e068) {
            gfx_drawUiPart(base + g_3d1e58[(g_1dde7f8 + 1) / 10] * 12, x + 32, y);
            gfx_drawUiPart(base + g_3d1e58[(g_1dde7f8 + 1) % 10] * 12, x + 52, y);
        } else {
            gfx_drawUiPart(base + g_3d1e68[(g_1dde7f8 + 1) / 10] * 12, x + 32, y);
            gfx_drawUiPart(base + g_3d1e68[(g_1dde7f8 + 1) % 10] * 12, x + 52, y);
        }
        break;
    case 7:
        gfx_drawUiPart(base + 108, x, y);
        gfx_drawUiPartZAlpha(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    case 6:
        gfx_drawUiPart(base + 120, x, y);
        break;
    }
}
