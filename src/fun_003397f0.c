/* NON-MATCHING best attempt: best 84.2%: base hoisted before a while loop with char c fixes the branch shape (was 82.3%).
   Remaining: target hoists y-16 into s0 (5 saved regs, x s4,y s3,s s2,base s1); ours recomputes y-16 in the loop (4 regs).
   Earlier tries: int/char c, yy temp, do-while, inline base, if/else vs ternary base.
   Parked tier 2026-11-26: glyphU/glyphV inline helpers (as in matched sibling 0x335B20) fix the loop body -> 93.2%.
   Left: yy = y-16 coalesces into y's reg (target keeps y in s3, yy in s0 = 5 regs); base ternary gives bnezl, target bnez.
   no_branch_likely on and opt_common_subs off both made it worse. */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

static inline int glyphU(int c)
{
    c -= 32;
    return (c % 16) * 16;
}

static inline int glyphV(int c, int base)
{
    c -= 32;
    return (c / 16) * 16 + base;
}

/* menu_drawTextCentered 0x3397F0, 320 bytes */
/* desc: Draws a string centred on x with the 16x16 menu font, the flag picking one of two font variants. */
void menu_drawTextCentered(int x, int y, char *s, int flag)
{
    int len;
    int base;
    int yy;
    char c;
    len = FUN_0012a0f8(s);
    x -= (len / 2) * 16;
    if (len % 2 != 0) {
        x -= 8;
    }
    base = 384;
    if ((char)flag == 0) {
        base = 320;
    }
    if ((c = *s) != 0) {
        yy = y - 16;
        do {
            gfx_queueUiQuad(x, yy, -1, 16, 16, glyphU(c), glyphV(c, base), 16, 16, 255, 0, 1);
            s++;
            x += 16;
        } while ((c = *s) != 0);
    }
}
