#include "symbols.h"
extern void scene_DisplaySettingsDrawSignedValue(int, int, int);
#include "menuctx.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; char pad2[0x16]; int f; } SelEnt;   /* f: key config row */
typedef struct { int pad[4]; SelEnt *p; } S3347c0;

extern void menu_updateItemExit(void *);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartZAlpha(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d20d0[];
extern Col g_3d21d8;
extern Col g_3d21c0;
extern char g_3d21cc[];
extern char g_3d21e4[];
extern unsigned char g_3d2218[];
extern unsigned char g_3d2220[];
extern unsigned char g_3d2228[];
extern unsigned char g_3d1e48[];
extern unsigned char g_3d1e80[];
extern UiPart g_3d1b10[];
extern char g_3d1b88[];

/* scene_DisplaySettingsItemTask 0x3347c0, 1104 bytes */
/* desc: Task that draws one row of the display settings screen with its current value. */
void scene_DisplaySettingsItemTask(S3347c0 *obj)
{
    char *b = g_3d20d0;
    int x, y;
    volatile Col *c;
    SelEnt *e;

    menu_updateItemExit(obj);
    e = obj->p;
    x = e->x;
    y = e->y;
    switch (e->id) {
    case 0:
        gfx_drawUiPart(b, x, y);
        break;
    case 1:
        c = (volatile Col *)&g_3d21d8;
        gfx_queueUiQuad(x, y - 16, -22477, 256, 288, c->a, c->b, c->c, c->d, 255, 0, 3);
        if (g_1dde818 == 2) {
            FUN_00203940(464, 380, 1);
            g_menuCtx->in.f8c = 0;
            FUN_002076c0();
        }
        break;
    case 2:
        gfx_drawUiPart(b + 12, x - 96, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + 84, x + 32, y);
        gfx_drawUiPart(b + g_3d2218[g_9cb280] * 12, x + 96, y);
        break;
    case 3:
        gfx_drawUiPart(b + 24, x - 160, y);
        gfx_drawUiPart(b + 36, x - 32, y);
        gfx_drawUiPart(b + 168, x, y);
        scene_DisplaySettingsDrawSignedValue(g_9cb283, x + 32, y);
        break;
    case 4:
        gfx_drawUiPart(b + 24, x - 160, y);
        gfx_drawUiPart(b + 48, x - 32, y);
        gfx_drawUiPart(b + 168, x, y);
        scene_DisplaySettingsDrawSignedValue(g_9cb284, x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(b + 60, x - 96, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + g_3d2220[g_9cb282] * 12, x + 32, y);
        break;
    case 6:
        gfx_drawUiPart(b + 72, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(b + 84, x + 32, y);
        gfx_drawUiPart(&g_3d1b10[g_3d1e48[g_9cb281]], x + 96, y);
        break;
    case 7:
        gfx_drawUiPart(b + 276, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(&g_3d1b10[g_3d1e80[g_9cb285]], x + 32, y);
        break;
    case 8:
        gfx_drawUiPart(b + 288, x - 160, y);
        gfx_drawUiPart(b + 168, x, y);
        gfx_drawUiPart(g_3d20d0 + g_3d2228[g_9cb286] * 12, x + 32, y);
        break;
    case 10:
        gfx_drawUiPart(b + 180, x, y);
        gfx_drawUiPartZAlpha(b + 228, x, y, -22488, 160);
        c = (volatile Col *)&g_3d21c0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 3);
        gfx_drawUiPartZAlpha(g_3d21cc, x + 96, y, -22488, 160);
        break;
    case 9:
        gfx_drawUiPart(g_3d1b88, x, y);
        break;
    }
}
