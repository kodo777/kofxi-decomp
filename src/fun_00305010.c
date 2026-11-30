#include "symbols.h"

extern void gfx_initSpriteWork(int *);

/* FUN_00305010 0x305010, 80 bytes */
int FUN_00305010(int *p, int a1, int a2)
{
    gfx_initSpriteWork(p);
    p[1] = a1;
    p[0] = a2;
    return 0;
}
