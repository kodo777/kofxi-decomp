#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;

extern void FUN_00302c50(unsigned short *, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern unsigned short g_3d1cc0[];
extern unsigned short g_3d1cd8[];
extern Col g_3d1ccc;
extern unsigned short g_3d1e04[];
extern Col g_3d1e10;
extern unsigned short g_3d1e1c[];

/* FUN_00334170 0x334170, 352 bytes */
void FUN_00334170(int a)
{
    int y = (g_1dde808 << 5) + 0x90;
    volatile Col *c;
    if (g_1dde808 == 5) {
        FUN_00302c50(g_3d1cc0, 480, 400, -22487);
        c = (volatile Col *)&g_3d1ccc;
        FUN_00302ea0(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        FUN_00302c50(g_3d1cd8, 576, 400, -22487);
    } else {
        FUN_00302c50(g_3d1e04, 128, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        FUN_00302ea0(160, y - 16, -22487, 320, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        FUN_00302c50(g_3d1e1c, 480, y, -22487);
    }
    if (g_1dde818 >= 3) {
        task_destroy(a);
    }
}
