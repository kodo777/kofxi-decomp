#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

static inline int glyphU(int c)
{
    c -= 32;
    return (c % 16) * 16;
}

static inline int glyphV(int c)
{
    c -= 32;
    return (c / 16) * 16 + 320;
}

/* scene_RecordsDrawInitials 0x335B20, 208 bytes */
/* desc: Draws three glyphs of a ranking entry's name string. */
void scene_RecordsDrawInitials(int x, int y, char *s)
{
    int i;
    int yy = y - 16;
    for (i = 0; i < 3; i++) {
        gfx_queueUiQuad(x, yy, -22477, 16, 16, glyphU(*s), glyphV(*s), 16, 16, 255, 0, 3);
        s++;
        x += 16;
    }
}
