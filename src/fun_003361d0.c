#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;

extern void menu_updateItemExit(Arg *);
extern void gfx_drawUiPart(char *, int, int);
extern void gfx_drawUiPartZAlpha(char *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1b10[];
extern unsigned char g_3d1e80[];
extern char g_3d1ce4[];
extern char g_3d1cfc[];
extern Col g_3d1cf0;
extern unsigned char g_9cb288;

/* scene_SaveDataMenuItemTask 0x3361D0, 464 bytes */
/* desc: Task that draws one row of the option sub-screen that saves and loads data. */
void scene_SaveDataMenuItemTask(Arg *arg)
{
    char *b = g_3d1b10;
    MEnt *e;
    int x, y;
    volatile Col *c;

    menu_updateItemExit(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    switch (e->t) {
    case 0:
        gfx_drawUiPart(b + 0x270, x, y);
        break;
    case 1:
        gfx_drawUiPart(b + 0x288, x - 64, y);
        break;
    case 2:
        gfx_drawUiPart(b + 0x27c, x - 64, y);
        break;
    case 3:
        gfx_drawUiPart(b + 0x294, x - 160, y);
        gfx_drawUiPart(b + 0x288, x - 64, y);
        gfx_drawUiPart(b + 0x60, x, y);
        gfx_drawUiPart(b + g_3d1e80[g_9cb288] * 12, x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(b + 0x6c, x, y);
        gfx_drawUiPartZAlpha(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    case 4:
        gfx_drawUiPart(b + 0x78, x, y);
        break;
    }
}
