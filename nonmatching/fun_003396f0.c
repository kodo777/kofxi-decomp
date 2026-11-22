/* NON-MATCHING best attempt: best 87.9%: retry 85.5% (kept 87.9 attempt). base=384 default-first then if 0/2 matches target li-in-delay-slot shape; still y kept in s-reg instead of hoisted y-16 in s0, missing dsll32/dsra32 re-extend of ch + duplicated (ch-32). Tried: base-default-first, while loop, static inline drawGlyph(x,y,char ch,base) helper (identical output to non-inline). Untried: unsigned char str, short/int ch via (char) cast twice, y as short param, permuter */
#include "symbols.h"

extern void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

static inline void drawGlyph(int x, int y, char ch, int base)
{
    FUN_00302ea0(x, y - 16, -22477, 16, 16, ((ch - 32) % 16) * 16, base + ((ch - 32) / 16) * 16, 16, 16, 255, 0, 1);
}

/* FUN_003396f0 0x3396F0, 256 bytes */
void FUN_003396f0(int x, int y, char *str, int kind)
{
    int base;

    base = 384;
    if ((char)kind == 0) {
        base = 320;
    } else if ((char)kind == 2) {
        base = 448;
    }
    while (*str != 0) {
        drawGlyph(x, y, *str, base);
        str++;
        x += 16;
    }
}
