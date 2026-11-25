/* NON-MATCHING best attempt: best 84.3%: #pragma opt_common_subs off around the function (65.9 -> 84.3%, same length) fixes the copy-propagated s; s now computed into s0 before the calls like target. Remaining: with CSE off ours reloads p[0] (lhu) in the first branch and at the loop body top, target reuses the lhu v1 from the test (andi v0,v1); this shifts addiu s2,8 and the a0/a1 arg setup order. Tried: explicit local i=p[0] / while((i=p[0])!=0) with CSE off -> copy-propagation of s comes back (worse); opt_propagation off instead (CSE on) -> 77.5%, extra saved reg s3, 548 bytes. Untried: CSE off + local only in loop or only in first branch, opt_common_subs off combined with opt_propagation off, register keyword on the local */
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

/* FUN_0032dee0 0x32DEE0, 528 bytes */
#pragma push
#pragma opt_common_subs off
void FUN_0032dee0(unsigned short a, unsigned short b, unsigned short *p, char *base)
{
    if (p != g_1da4790) {
        if (p[0] != 0 && p[1] == 0) {
            char *s = img(base, p[0]);
            p += 4;
            draw(0, 0, a * 8, b * 8, s);
        } else {
            draw(0, 0, a * 8 + 8, b * 8 + 8, g_1dcf3c0);
            while (p[0] != 0) {
                unsigned short c = p[1], d = p[2], e = p[3];
                char *s = img(base, p[0]);
                p += 4;
                draw(d * 8, e * 8, 8, c * 8, s);
            }
        }
        g_1da4790 = p;
    }
}
#pragma pop
