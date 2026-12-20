#include "symbols.h"

typedef struct { char b[96]; } E96;
extern void FUN_00314ab0(float x, float y, float z, void *a, E96 *b);

/* gfx_drawSpriteList 0x314DA0, 160 bytes */
/* desc: Draws each of n consecutive sprite records at the given position. */
void gfx_drawSpriteList(void *a, E96 *p, unsigned n, float x, float y, float z)
{
    unsigned i = 0;
    E96 *q = p;
    if (n != 0) {
        do {
            FUN_00314ab0(x, y, z, a, q++);
            i++;
        } while (i < n);
    }
}
