/* NON-MATCHING best attempt: best 94.0%: branch polarity fixed (if (g_1ddea78 == 2) {y+i*32-32 loop} else {y+i*32 loop}; old note had it reversed). Block-local int w = z per branch gives same size (424) but w is hoisted to s5 before the branch; target copies a3 per path after blez (z=s1 in ==2 path, s2 in else) and numbers i=s5,y=s4,p1=s3,p2=s2 (ours i=s4,y=s3,p1=s2,p2=s1). Extra nop after b at 0x34060c still missing. Tried: plain shared i (92.2%, 416 bytes), static inline helper with off param (no per-path z copy) */
#include "symbols.h"

extern void FUN_00302ae0(void *, int, int);

/* FUN_003404d0 0x3404D0, 432 bytes */
void FUN_003404d0(unsigned char a, unsigned char n, int y, int z)
{
    if (g_1ddea78 == 2) {
        int w = z;
        int i;
        for (i = 0; i < n; i++) {
            if (i == a)
                FUN_00302ae0(g_3d3830 + g_3d3e98[i] * 12, y + i * 32 - 32, w);
            else
                FUN_00302ae0(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32 - 32, w);
        }
    } else {
        int w = z;
        int i;
        for (i = 0; i < n; i++) {
            if (i == a)
                FUN_00302ae0(g_3d3830 + g_3d3e98[i] * 12, y + i * 32, w);
            else
                FUN_00302ae0(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32, w);
        }
    }
}
