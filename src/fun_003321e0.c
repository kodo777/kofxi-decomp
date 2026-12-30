#include "symbols.h"

typedef struct { int a, b, c; } V12;
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char type; char pad; short x; short y; } SEnt;

extern void menu_updateItemExit(Task *);
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartZAlpha(void *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, unsigned short, unsigned short, unsigned short, unsigned short, int, int, int);
extern V12 g_3d1b10[];
extern unsigned char g_arcadeModeLabelParts[], g_3d1e48[], g_3d1e40[], g_3d1e80[];
extern char g_3d1ce4[], g_3d1cfc[];
extern Col g_3d1cf0;

/* scene_GameSettingsItemTask 0x3321E0, 1568 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Item task of the game settings screen that draws each row's label and current g_gameOpts value. */
void scene_GameSettingsItemTask(Task *o)
{
    V12 *b = g_3d1b10;
    int x, y, i;
    menu_updateItemExit(o);
    x = ((SEnt *)o->work)->x;
    y = ((SEnt *)o->work)->y;
    switch (((SEnt *)o->work)->type) {
    case 0:
        gfx_drawUiPart(b, x, y);
        break;
    case 1:
        gfx_drawUiPart(&b[66], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_arcadeModeLabelParts[g_gameOpts.arcadeMode]], x + 32, y);
        break;
    case 2:
        gfx_drawUiPart(&b[1], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o1]], x + 32, y);
        break;
    case 3:
        gfx_drawUiPart(&b[2], x - 136, y);
        gfx_drawUiPart(&b[8], x, y);
        switch (g_gameOpts.o2) {
        case 0:
            gfx_drawUiPart(&b[32], x + 32, y);
            break;
        case 1:
            gfx_drawUiPart(&b[31], x + 32, y);
            gfx_drawUiPart(&b[32], x + 112, y);
            break;
        case 2:
            gfx_drawUiPart(&b[34], x + 32, y);
            break;
        case 3:
            gfx_drawUiPart(&b[31], x + 32, y);
            gfx_drawUiPart(&b[33], x + 112, y);
            break;
        case 4:
            gfx_drawUiPart(&b[33], x + 32, y);
            break;
        case 5:
            gfx_drawUiPart(&b[60], x + 32, y);
            break;
        }
        break;
    case 4:
        gfx_drawUiPart(&b[61], x - 192, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o4]], x + 32, y);
        break;
    case 5:
        gfx_drawUiPart(&b[67], x - 256, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e80[g_gameOpts.o3]], x + 32, y);
        break;
    case 6: {
        int xm, xp;
        gfx_drawUiPart(&b[3], x - 224, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o5;
        gfx_drawUiPart(&b[g_3d1e48[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e48[g_gameOpts.o6]], xp, y);
        break;
    }
    case 7: {
        int xm, xp;
        gfx_drawUiPart(&b[4], x - 224, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o7;
        gfx_drawUiPart(&b[g_3d1e40[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e40[g_gameOpts.o8]], xp, y);
        break;
    }
    case 8: {
        int xm, xp;
        gfx_drawUiPart(&b[5], x - 192, y);
        gfx_drawUiPart(&b[6], xm = x - 32, y);
        gfx_drawUiPart(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o9;
        gfx_drawUiPart(&b[g_3d1e40[i]], xp, y);
        y += 24;
        gfx_drawUiPart(&b[7], xm, y);
        gfx_drawUiPart(&b[8], x, y);
        gfx_drawUiPart(&b[g_3d1e40[g_gameOpts.oA]], xp, y);
        break;
    }
    case 10: {
        volatile Col *c;
        gfx_drawUiPart(&b[9], x, y);
        gfx_drawUiPartZAlpha(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        gfx_queueUiQuad(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        gfx_drawUiPartZAlpha(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    }
    case 9:
        gfx_drawUiPart(&b[10], x, y);
        break;
    }
}
#pragma pop
