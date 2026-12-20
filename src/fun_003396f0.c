#include "symbols.h"

extern void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

#pragma push
#pragma opt_dead_assignments off
static inline void drawGlyphI(int x, int y, int ch, int base)
{
    int c;
    c = (char)ch;
    FUN_00302ea0(x, y, -22477, 16, 16, ((c - 32) % 16) * 16, base + ((c - 32) / 16) * 16, 16, 16, 255, 0, 1);
}

static inline void drawGlyph(int x, int y, char ch, int base)
{
    drawGlyphI(x, y, ch, base);
}

/* FUN_003396f0 0x3396F0, 256 bytes */
void FUN_003396f0(int x, int y, char *str, int kind)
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
