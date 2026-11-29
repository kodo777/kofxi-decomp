#include "symbols.h"

/* gfx_setSpriteCornerColors 0x305060, 48 bytes */
/* desc: Writes one value into four consecutive per-corner words and a second value into the next four. */
void gfx_setSpriteCornerColors(int *p, int a, int b)
{
    p[6] = a;
    p[10] = b;
    p[7] = a;
    p[11] = b;
    p[8] = a;
    p[12] = b;
    p[9] = a;
    p[13] = b;
}
