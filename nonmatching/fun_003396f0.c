/* NON-MATCHING best attempt: best 89.7%: pragma opt_dead_assignments off + manual hoist 'if (*str) { yy = y - 16; do {...} while (*str); }' fixes prologue/saved regs (s0=y-16, s1=base, s2=str, s3=x) 87.9->89.7 (pragma alone 81.1%). Left: target computes (ch-32) twice (once for %, again for /) where ours CSEs it into a0; adding opt_common_subs off worse (unhoists, many diffs). Untried: separate temps for the two (ch-32), (ch-32)&15-style split, int ch local, permuter */
#include "symbols.h"

extern void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

static inline void drawGlyph(int x, int y, char ch, int base)
{
    FUN_00302ea0(x, y, -22477, 16, 16, ((ch - 32) % 16) * 16, base + ((ch - 32) / 16) * 16, 16, 16, 255, 0, 1);
}

#pragma push
#pragma opt_dead_assignments off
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
