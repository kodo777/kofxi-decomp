#include "symbols.h"

typedef struct { int a, b, c; } V12;
typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char type; char pad; short x; short y; } SEnt;
typedef struct { char pad[16]; SEnt *e; } Obj;

extern void menu_updateItemExit(Obj *);
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302cb0(void *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, unsigned short, unsigned short, unsigned short, unsigned short, int, int, int);
extern V12 g_3d1b10[];
extern unsigned char g_3d1e88[], g_3d1e48[], g_3d1e40[], g_3d1e80[];
extern char g_3d1ce4[], g_3d1cfc[];
extern Col g_3d1cf0;

/* scene_GameSettingsItemTask 0x3321E0, 1568 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Item task of the game settings screen that draws each row's label and current g_gameOpts value. */
void scene_GameSettingsItemTask(Obj *o)
{
    V12 *b = g_3d1b10;
    int x, y, i;
    menu_updateItemExit(o);
    x = o->e->x;
    y = o->e->y;
    switch (o->e->type) {
    case 0:
        FUN_00302ae0(b, x, y);
        break;
    case 1:
        FUN_00302ae0(&b[66], x - 136, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e88[g_gameOpts.o0]], x + 32, y);
        break;
    case 2:
        FUN_00302ae0(&b[1], x - 136, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e48[g_gameOpts.o1]], x + 32, y);
        break;
    case 3:
        FUN_00302ae0(&b[2], x - 136, y);
        FUN_00302ae0(&b[8], x, y);
        switch (g_gameOpts.o2) {
        case 0:
            FUN_00302ae0(&b[32], x + 32, y);
            break;
        case 1:
            FUN_00302ae0(&b[31], x + 32, y);
            FUN_00302ae0(&b[32], x + 112, y);
            break;
        case 2:
            FUN_00302ae0(&b[34], x + 32, y);
            break;
        case 3:
            FUN_00302ae0(&b[31], x + 32, y);
            FUN_00302ae0(&b[33], x + 112, y);
            break;
        case 4:
            FUN_00302ae0(&b[33], x + 32, y);
            break;
        case 5:
            FUN_00302ae0(&b[60], x + 32, y);
            break;
        }
        break;
    case 4:
        FUN_00302ae0(&b[61], x - 192, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e48[g_gameOpts.o4]], x + 32, y);
        break;
    case 5:
        FUN_00302ae0(&b[67], x - 256, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e80[g_gameOpts.o3]], x + 32, y);
        break;
    case 6: {
        int xm, xp;
        FUN_00302ae0(&b[3], x - 224, y);
        FUN_00302ae0(&b[6], xm = x - 32, y);
        FUN_00302ae0(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o5;
        FUN_00302ae0(&b[g_3d1e48[i]], xp, y);
        y += 24;
        FUN_00302ae0(&b[7], xm, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e48[g_gameOpts.o6]], xp, y);
        break;
    }
    case 7: {
        int xm, xp;
        FUN_00302ae0(&b[4], x - 224, y);
        FUN_00302ae0(&b[6], xm = x - 32, y);
        FUN_00302ae0(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o7;
        FUN_00302ae0(&b[g_3d1e40[i]], xp, y);
        y += 24;
        FUN_00302ae0(&b[7], xm, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e40[g_gameOpts.o8]], xp, y);
        break;
    }
    case 8: {
        int xm, xp;
        FUN_00302ae0(&b[5], x - 192, y);
        FUN_00302ae0(&b[6], xm = x - 32, y);
        FUN_00302ae0(&b[8], x, y);
        xp = x + 32;
        i = g_gameOpts.o9;
        FUN_00302ae0(&b[g_3d1e40[i]], xp, y);
        y += 24;
        FUN_00302ae0(&b[7], xm, y);
        FUN_00302ae0(&b[8], x, y);
        FUN_00302ae0(&b[g_3d1e40[g_gameOpts.oA]], xp, y);
        break;
    }
    case 10: {
        volatile Col *c;
        FUN_00302ae0(&b[9], x, y);
        FUN_00302cb0(g_3d1ce4, x, y, -22488, 160);
        c = (volatile Col *)&g_3d1cf0;
        FUN_00302ea0(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 1);
        FUN_00302cb0(g_3d1cfc, x + 96, y, -22488, 160);
        break;
    }
    case 9:
        FUN_00302ae0(&b[10], x, y);
        break;
    }
}
#pragma pop
