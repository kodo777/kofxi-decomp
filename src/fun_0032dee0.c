#include "symbols.h"

extern char g_1dde760[];
extern char g_1dcf3c0[];
extern void FUN_001017f0(char *, char *);
extern void FUN_00101150(int, int);

static inline void draw(short x, short y, short w, short h, char *img)
{
    FUN_001017f0((FUN_001014c8(g_1dde760, 0x3480, 8, 20, x, y, w, h), FUN_0010cee0(0), g_1dde760), img);
    FUN_00101150(0, 0);
}

static inline char *img(char *base, unsigned short i)
{
    return base + ((int)i << 6) / 2;
}

/* gfx_uploadSpriteTiles 0x32DEE0, 528 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Uploads a sprite's texture, either as one whole image or as a cleared area filled from a list of 8-pixel-wide tile
 * columns. */
void gfx_uploadSpriteTiles(unsigned short a, unsigned short b, unsigned short *p, char *base)
{
    unsigned short i;
    if (p != g_1da4790) {
        if ((i = p[0]) != 0 && p[1] == 0) {
            char *s;
            p += 4;
            s = img(base, i);
            draw(0, 0, a * 8, b * 8, s);
        } else {
            draw(0, 0, a * 8 + 8, b * 8 + 8, g_1dcf3c0);
            while ((i = p[0]) != 0) {
                unsigned short c = p[1], d = p[2], e = p[3];
                char *s;
                p += 4;
                s = img(base, i);
                draw(d * 8, e * 8, 8, c * 8, s);
            }
        }
        g_1da4790 = p;
    }
}
#pragma pop
