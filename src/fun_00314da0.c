#include "symbols.h"

typedef struct { char b[96]; } E96;
extern void gfx_queueSpriteEntry(void *a, E96 *b, float x, float y, float z);

/* gfx_drawSpriteList 0x314DA0, 160 bytes */
/* desc: Draws each of n consecutive sprite records at the given position. */
void gfx_drawSpriteList(void *a, E96 *p, unsigned n, float x, float y, float z)
{
    unsigned i = 0;
    E96 *q = p;
    if (n != 0) {
        do {
            gfx_queueSpriteEntry(a, q++, x, y, z);
            i++;
        } while (i < n);
    }
}
