#include "symbols.h"

extern void gfx_initSpriteWork(int *);

/* gfx_initSpriteWorkWithData 0x305010, 80 bytes */
/* desc: Initialises a sprite work and then sets its first two data pointers. */
int gfx_initSpriteWorkWithData(int *p, int a1, int a2)
{
    gfx_initSpriteWork(p);
    p[1] = a1;
    p[0] = a2;
    return 0;
}
