#include "symbols.h"
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(int a, int b);
extern unsigned char g_3d2288[];
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char t; signed char pad; short x; short y; } MEnt;
typedef struct { int pad[4]; MEnt *e; } Arg;
extern void menu_updateItemExit(Arg *);
extern void gfx_drawUiPart(char *, int, int);
extern void gfx_drawUiPartAlpha(char *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern char g_3d1ac0[];
extern char g_3d1ad8[];
extern char g_3d1ae4[];
extern char g_3d1afc[];
extern Col g_3d1acc;
extern Col g_3d1af0;
extern char g_3d2230[];
void scene_RecordsMenuItemTask(Arg *arg);

/* scene_RecordsMenu 0x334F60, 752 bytes */
/* desc: Option sub-menu with five entries that each open a ranking table page, plus exit. */
void scene_RecordsMenu(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 7) {
            switch (g_1dde7c8) {
            case 0:
                g_1dde7c8++;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                menu_createItemTask(scene_RecordsMenuItemTask, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
                g_1dde7c8++;
                break;
            case 6:
                menu_createLastItemTask(scene_RecordsMenuItemTask, 1, 6, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818++;
        g_1dde7d0++;
        break;
    case 2:
        g_1dde808 = (signed char)menu_stepSelectionVertical((signed char)g_1dde808, 6);
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 5)
                g_1dde818 = 4;
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_Records);
            g_1dde820 = g_3d2288[g_1dde808];
            g_1dde818 = 0;
            g_1dde800 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_OptionMenu);
            g_1dde820 = 1;
            g_1dde800 = 5;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
/* scene_RecordsMenuItemTask 0x335250, 464 bytes */
/* desc: Task that draws one entry of the records menu, highlighted when selected. */
void scene_RecordsMenuItemTask(Arg *arg)
{
    MEnt *e;
    int x, y, s;
    volatile Col *c;

    menu_updateItemExit(arg);
    e = arg->e;
    x = e->x;
    y = e->y;
    switch (e->t) {
    case 0:
        gfx_drawUiPart(g_3d2230, x, y);
        return;
    case 1: case 2: case 3: case 4: case 5: case 6:
        s = 192;
        if (e->t == 7) s = 64;
        if (g_1dde808 == e->t - 1) {
            gfx_drawUiPart(g_3d1ae4, x, y);
            c = (volatile Col *)&g_3d1af0;
            gfx_queueUiQuad(x + 32, y - 16, -22477, s, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
            gfx_drawUiPart(g_3d1afc, x + 32 + s, y);
        } else {
            gfx_drawUiPartAlpha(g_3d1ac0, x, y, 160);
            c = (volatile Col *)&g_3d1acc;
            gfx_queueUiQuad(x + 32, y - 16, -22477, s, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
            gfx_drawUiPartAlpha(g_3d1ad8, x + 32 + s, y, 160);
        }
        gfx_drawUiPart(g_3d2230 + e->t * 12, x, y);
        break;
    }
}
