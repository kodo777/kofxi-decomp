/* NON-MATCHING best attempt: best 61.7%: target keeps self-compares (a0==a0, v1==v1) unfolded and uses t-regs/extra copies (likely inlined helper); ours folds them away and allocates differently. Tried uchar/uint s,t and static inline helper with 4 args (worse 43.9%) */
#include "symbols.h"
#include "scene.h"

/* FUN_001654d0 0x1654d0, 224 bytes */
int FUN_001654d0(int *arg)
{
    int r = 0;
    int i = 0;
    unsigned int w = arg[0xdc / 4];
    unsigned char s = (w & 0xc) >> 2;
    unsigned char t = (w & 0x30) >> 4;
    int *p = (int *)&g_sides[s];
    while (i < (g_settings.opt0 == 1 ? 8 : 16)) {
        int *o = (int *)p[0x100 / 4];
        if (o != 0 && s == s && t == t) {
            int f = *(int *)(o[0x10 / 4] + 0x494);
            if ((f & 0x80000) && (f & 0x20000))
                r |= 2;
            if (!(f & 0x80000) && (f & 0x20000))
                r |= 1;
        }
        p++;
        i++;
    }
    return r;
}
