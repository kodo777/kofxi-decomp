/* NON-MATCHING best attempt: best 93.2%: glyphU/glyphV static inline helpers (int c; c -= 32; as in sibling 0x335B20) fix the loop body (84.2% -> 93.2%); left: yy = y - 16 after base coalesces into y's s-reg (target: y s3, yy s0, 5 saved regs) and base ternary gives bnezl where target has bnez + li in delay. no_branch_likely on / opt_common_subs off both worse. Register-only, permuter candidate */
/* NON-MATCHING best attempt: best 84.2%: base hoisted before a while loop with char c fixes the branch shape (was 82.3%).
   Remaining: target hoists y-16 into s0 (5 saved regs, x s4,y s3,s s2,base s1); ours recomputes y-16 in the loop (4 regs).
   Earlier tries: int/char c, yy temp, do-while, inline base, if/else vs ternary base.
   Parked tier 2026-11-26: glyphU/glyphV inline helpers (as in matched sibling 0x335B20) fix the loop body -> 93.2%.
   Left: yy = y-16 coalesces into y's reg (target keeps y in s3, yy in s0 = 5 regs); base ternary gives bnezl, target bnez.
   no_branch_likely on and opt_common_subs off both made it worse. */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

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

/* FUN_003397f0 0x3397F0, 320 bytes */
void FUN_003397f0(int x, int y, char *s, int flag)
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
    base = (char)flag == 0 ? 320 : 384;
    yy = y - 16;
    while ((c = *s) != 0) {
        FUN_00302ea0(x, yy, -1, 16, 16, glyphU(c), glyphV(c, base), 16, 16, 255, 0, 1);
        s++;
        x += 16;
    }
}
