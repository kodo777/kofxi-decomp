/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap5 gives 87.65% (was 87.59% as saved); best 87.6% (saved, unchanged); this session: optsweep opt_propagation off on the saved code gave only 77.2% objdiff (adds a loop-entry guard slti/beqz, target is a do-while shape) - drop it. Writing the clamp as r = (r + tr > 255) ? 255 : r + tr (divides first, tint added inside the clamp) gives the target's add-right-before-each-clamp order and the sum registers (t6 r, t5 g, t4 b, i in $9) match, 83.4%; what's left is register shifts: target tg/tr/tb = a0/a1/v1, multiplier 0x8421085 in v0, 255 in s2, 0x80000000 in t7, src a3, dst a2; ours keeps v0 as a loop temp so everything moves up one, and the loop schedules srl 5/andi b before srl 10 (target: srl 10, srl 5, andi r,g,b). A static inline loop-body helper gave identical code (83.4%). Next: combine the in-clamp form with the saved attempt's other shapes, then the permuter */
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
            g = ((c >> 5 & 0x1f) * 255) / 31 + tg;
            b = ((c & 0x1f) * 255) / 31 + tb;
            r = (r > 255) ? 255 : r;
            g = (g > 255) ? 255 : g;
            b = (b > 255) ? 255 : b;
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
