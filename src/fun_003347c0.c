#include "symbols.h"
#include "menuctx.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { signed char id; char pad; short x; short y; } SelEnt;
typedef struct { int pad[4]; SelEnt *p; } S3347c0;

extern void FUN_00330220(void *);
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302cb0(void *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00203940(int, int, int);
extern void FUN_002076c0(void);
extern void FUN_00334c10(int, int, int);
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
extern char g_3d1b10[];
extern char g_3d1b88[];

/* FUN_003347c0 0x3347c0, 1104 bytes */
void FUN_003347c0(S3347c0 *obj)
{
    char *b = g_3d20d0;
    int x, y;
    volatile Col *c;
    SelEnt *e;

    FUN_00330220(obj);
    e = obj->p;
    x = e->x;
    y = e->y;
    switch (e->id) {
    case 0:
        FUN_00302ae0(b, x, y);
        break;
    case 1:
        c = (volatile Col *)&g_3d21d8;
        FUN_00302ea0(x, y - 16, -22477, 256, 288, c->a, c->b, c->c, c->d, 255, 0, 3);
        if (g_1dde818 == 2) {
            FUN_00203940(464, 380, 1);
            g_menuCtx->in.f8c = 0;
            FUN_002076c0();
        }
        break;
    case 2:
        FUN_00302ae0(b + 12, x - 96, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00302ae0(b + 84, x + 32, y);
        FUN_00302ae0(b + g_3d2218[g_9cb280] * 12, x + 96, y);
        break;
    case 3:
        FUN_00302ae0(b + 24, x - 160, y);
        FUN_00302ae0(b + 36, x - 32, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00334c10(g_9cb283, x + 32, y);
        break;
    case 4:
        FUN_00302ae0(b + 24, x - 160, y);
        FUN_00302ae0(b + 48, x - 32, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00334c10(g_9cb284, x + 32, y);
        break;
    case 5:
        FUN_00302ae0(b + 60, x - 96, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00302ae0(b + g_3d2220[g_9cb282] * 12, x + 32, y);
        break;
    case 6:
        FUN_00302ae0(b + 72, x - 160, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00302ae0(b + 84, x + 32, y);
        FUN_00302ae0(g_3d1b10 + g_3d1e48[g_9cb281] * 12, x + 96, y);
        break;
    case 7:
        FUN_00302ae0(b + 276, x - 160, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00302ae0(g_3d1b10 + g_3d1e80[g_9cb285] * 12, x + 32, y);
        break;
    case 8:
        FUN_00302ae0(b + 288, x - 160, y);
        FUN_00302ae0(b + 168, x, y);
        FUN_00302ae0(g_3d20d0 + g_3d2228[g_9cb286] * 12, x + 32, y);
        break;
    case 10:
        FUN_00302ae0(b + 180, x, y);
        FUN_00302cb0(b + 228, x, y, -22488, 160);
        c = (volatile Col *)&g_3d21c0;
        FUN_00302ea0(x + 32, y - 16, -22488, 64, 32, c->a, c->b, c->c, c->d, 160, 0, 3);
        FUN_00302cb0(g_3d21cc, x + 96, y, -22488, 160);
        break;
    case 9:
        FUN_00302ae0(g_3d1b88, x, y);
        break;
    }
}
