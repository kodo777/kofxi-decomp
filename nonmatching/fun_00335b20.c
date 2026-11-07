/* NON-MATCHING best attempt: best 97.1%: target recomputes (c-32) before the /16 and swaps v1/a0 for the 16/3 stack args; ours CSEs it. Also tried (opus retry): c=*s-32 local (91%, unhoists y-16), reloading *s in two u/v exprs, static inline helper with c param (all 97.1%). Likely permuter/regalloc case */
#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

static inline void drawGlyph(int x, int y, int c)
{
    FUN_00302ea0(x, y, -22477, 16, 16, (c % 16) * 16, (c / 16) * 16 + 320, 16, 16, 255, 0, 3);
}

/* FUN_00335b20 0x335B20, 208 bytes */
void FUN_00335b20(int x, int y, char *s)
{
    int i;
    int yy = y - 16;
    for (i = 0; i < 3; i++) {
        drawGlyph(x, yy, *s - 32);
        s++;
        x += 16;
    }
}
