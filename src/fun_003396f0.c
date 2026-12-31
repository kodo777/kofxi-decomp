#include "symbols.h"

extern void gfx_queueUiQuad(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

#pragma push
#pragma opt_dead_assignments off
static inline void drawGlyphI(int x, int y, int ch, int base)
{
    int c;
    c = (char)ch;
    gfx_queueUiQuad(x, y, -22477, 16, 16, ((c - 32) % 16) * 16, base + ((c - 32) / 16) * 16, 16, 16, 255, 0, 1);
}

static inline void drawGlyph(int x, int y, char ch, int base)
{
    drawGlyphI(x, y, ch, base);
}

/* menu_drawText 0x3396F0, 256 bytes */
/* desc: Draws a string with the 16x16 menu font from a start position, the kind argument picking one of three font variants. */
void menu_drawText(int x, int y, char *str, int kind)
{
    int base;
    int yy;

    base = 384;
    if ((char)kind == 0) {
        base = 320;
    } else if ((char)kind == 2) {
        base = 448;
    }
    if (*str != 0) {
        yy = y - 16;
        do {
            drawGlyph(x, yy, *str, base);
            str++;
            x += 16;
        } while (*str != 0);
    }
}
#pragma pop
