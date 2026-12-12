/* NON-MATCHING best attempt: best 89.7%: only real diff is CSE of (ch-32): target sign-extends ch into a0 (dsll32/dsra32) then computes a0-32 twice (for % and again after the % branch for /); ours CSEs it once. Rule-wise not a colouring problem: an extra/merged value (CSE), so the creation order is fine but one virtual reg too few. Tried 2026-12-12: opt_common_subs off around the static inline only (no effect, inline takes caller's pragmas) 89.7; inline param int ch (CSE disappears, ch-32 recomputed like target, but the char sign-extend is lost: 88.5, 8 bytes short); char wrapper inline -> int inner inline (89.7, CSE back). Untried: explicit (int)(char) cast of int param inside, ch as signed char/short param, computing the row via a separate non-inline-pure form, permuter */
#include "symbols.h"

extern void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

#pragma push
#pragma opt_dead_assignments off
static inline void drawGlyphI(int x, int y, int ch, int base)
{
    FUN_00302ea0(x, y, -22477, 16, 16, ((ch - 32) % 16) * 16, base + ((ch - 32) / 16) * 16, 16, 16, 255, 0, 1);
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
