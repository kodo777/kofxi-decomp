#include "symbols.h"
void FUN_0032dc80(int a, int b);
void FUN_0032dee0(int a, int b, int c, int d);

typedef struct S32fa80 {
    char pad0[0xc];
    unsigned short c;
    unsigned short e;
    int f10;
    char pad14[4];
    int f18;
    int f1c;
} S32fa80;
void FUN_0032f6e0(S32fa80 *p);

/* fun_0032fa80 0x32FA80, 112 bytes */
/* desc: Queued draw callback for the second pass of a sprite entry, queued when its source has the extra flag set. */
void gfx_drawSpriteOverlayCallback(S32fa80 *p)
{
    g_1da47a0 = 0;
    g_1da479c = 0;
    g_1da4798 = 0;
    g_1da4794 = 0;
    FUN_0032dc80(p->f10, 0);
    FUN_0032dee0(p->c, p->e, p->f18, p->f1c);
    FUN_0032f6e0(p);
}
