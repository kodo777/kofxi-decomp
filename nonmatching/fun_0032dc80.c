/* NON-MATCHING best attempt: best 92.2% (was 87.7%), size now 600=600: mixed clamp form - r = div + tr then r = (r>255)?255:r (add early), but g = (g + tg > 255) ? 255 : g + tg and same for b (add inside the clamp) reproduces the target's add placement exactly (r add before the g/b divides finish, g/b adds after each preceding clamp). Remaining diff is register/schedule only: target dst in a2($6) and loop temp t0($8); ours dst in $8 and the temp in $6 - this breaks colouring rule step 2 (dst is created before the loop temps, so the later temp gets coloured first into the lowest free reg; target has dst lower, so in the original dst's vreg is created after the temp or the temp is coalesced differently); also the sum zero-inits go t6,t5,t4 instead of t4,t5,t6 and the loop tail schedules sb/sr adds and i++ before the store or-chain (target: or b|0x80000000, sr+=r, sll g, i++, or, sb+=b, or, sg+=g, sw). Tried this session: dropping c (direct *src, 3 loads, more s-regs, worse); opt_common_subs off on the all-in-clamp form (constants rematerialised, much worse). Next: permuter on this code; try dst assigned inside/after loop setup (e.g. dst = g_1dde4c0 + i form or pointer computed after sr/sg/sb init order swaps) */
#include "symbols.h"

extern void FUN_001017f0(void *, void *);
extern void FUN_00101150(int, int);

/* FUN_0032dc80 0x32DC80, 608 bytes */
void FUN_0032dc80(unsigned short *pal, unsigned int tint)
{
    int sr, sg, sb;
    int i;
    int tg, tr, tb;
    int r, g, b;
    unsigned int c;
    unsigned int *dst;
    unsigned short *src;

    if (g_1da4780 != (int)pal || tint != g_1dcf398) {
        tr = (tint & 0xff0000) >> 16;
        tg = (tint & 0xff00) >> 8;
        tb = tint & 0xff;
        g_1dde4c0[0] = 0;
        sr = 0;
        sg = 0;
        sb = 0;
        src = pal + 1;
        dst = &g_1dde4c0[1];
        for (i = 1; i < 16; i++) {
            c = *src;
            r = ((c >> 10 & 0x1f) * 255) / 31 + tr;
            g = ((c >> 5 & 0x1f) * 255) / 31;
            b = ((c & 0x1f) * 255) / 31;
            r = (r > 255) ? 255 : r;
            g = (g + tg > 255) ? 255 : g + tg;
            b = (b + tb > 255) ? 255 : b + tb;
            sr += r;
            sb += b;
            sg += g;
            *dst = r | ((b << 16) | 0x80000000 | (g << 8));
            src++;
            dst++;
        }
        g_1dde4c0[0] = (sr / 15) | (((sb / 15) << 16) | ((sg / 15) << 8));
        FUN_001014c8(g_1dde700, 16000, 1, 0, 0, 0, 8, 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_1dde700, g_1dde4c0);
        FUN_00101150(0, 0);
        g_1da4780 = (int)pal;
        g_1dcf398 = tint;
    }
}
