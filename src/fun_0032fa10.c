#include "symbols.h"
void FUN_0032dc80(int a, int b);
void FUN_0032dee0(int a, int b, int c, int d);

typedef struct S32fa10 {
    char pad0[0xc];
    unsigned short c;
    unsigned short e;
    int f10;
    char pad14[4];
    int f18;
    int f1c;
    char pad20[0x64 - 0x20];
    int f64;
} S32fa10;
void gfx_drawSpriteCell(S32fa10 *p);

/* fun_0032fa10 0x32FA10, 112 bytes */
/* desc: Queued draw callback that sets up the palette and texture state and draws the sprite entry. */
void gfx_drawSpriteCallback(S32fa10 *p)
{
    g_1da47a0 = 0;
    g_1da479c = 0;
    g_1da4798 = 0;
    g_1da4794 = 0;
    FUN_0032dc80(p->f10, p->f64);
    FUN_0032dee0(p->c, p->e, p->f18, p->f1c);
    gfx_drawSpriteCell(p);
}
