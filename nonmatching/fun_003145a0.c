/* NON-MATCHING best attempt: best 59.1%: col as int (sra for cr/cg), *(G += 4) = v; with non-volatile view #define G (*(int **)&g_1dc0370) matches target's sw v,0x10(old) (57.7->59.1); remaining: s8 = x*16+0x6c00 CSE'd between header and post-loop point because CW folds both 0.0f + x and x + 0.0f to x (target keeps mtc1 zero; add.s f0,f0,f22), r*0.0f+x also folded; need an unfoldable zero (not tried: volatile/static float zero, cs/sn reuse after loop, pragma opt_common_subs off / schedule off per optsweep); tail k=(n+2)*2+1 CSE not reproduced; FUN_0010cee0(0) only arg in target */
/* NON-MATCHING best attempt: best 57.7%: GS circle packet builder; frame 0xb0 vs 0xa0 (extra s8, float regs x/y/r shifted one up vs target f22/f21/f20+f23 cs), header dli const order differs; tried implicit float->int, ang CSE, r*sin fused, decl order, a360 accumulator */
#include "symbols.h"
#include "divcheck.h"

extern float math_cosDeg(int a);

typedef struct {
    int col;
    float x, y, r;
    unsigned int n;
} Circ3145a0;

/* non-volatile view: target reuses the just-stored pointer (old + 16) */
#define G (*(int **)&g_1dc0370)

#define YADJ(v) (g_9cb280 ? ((((v) - 0x8000) * 0x1c0) / 480) + 0x8000 : (v))

/* FUN_003145a0 0x3145A0, 1296 bytes */
void FUN_003145a0(Circ3145a0 *c)
{
    float cs, sn;
    int col = c->col;
    float x = c->x;
    unsigned int n = c->n;
    float y = c->y;
    float r = c->r;
    int a = ((col & 0xff000000) >> 24) + 1;
    int ha = a / 2;
    int cr, cg, cb;
    unsigned int i;
    int yy, xx;
    unsigned int ang, a360;
    long *hd = (long *)g_700000d0;

    G = (int *)g_700000d0;
    hd[0] = (unsigned int)(n + 2) | (0x8000 | (long)0x2026c000 << 32);   /* GIFtag: NLOOP n + 2, EOP, PRE, PRIM 0x26C, PACKED, NREG 2 (as the original: lui 0x2026/ori 0xc000/dsll32, li 0x8000). Was "(n + 2) | 0x2026c0008000L << 32", 59.1%: NREG 12 and no EOP, which desynchronised the port GIF stream from the title (2026-12-21); this correct form scores 31.9% (one more saved register shifts the allocation) */
    hd[1] = 0x51;
    cb = col & 0xff;
    cr = (col & 0xff0000) >> 16;
    cg = (col & 0xff00) >> 8;
    *(G += 4) = cr;
    G[1] = cg;
    G[2] = cb;
    G[3] = ha;
    xx = x;
    *(G += 4) = xx * 16 + 0x6c00;
    yy = y;
    yy = yy * 16 + 0x7100;
    G[1] = YADJ(yy);
    G[2] = -0x57cd;
    G[3] = 0;
    G += 4;
    for (i = 0, a360 = 0; i < n; i++, a360 += 360) {
        ang = a360 / n;
        cs = math_sinDeg(ang);
        sn = math_cosDeg(ang);
        G[0] = cr;
        G[1] = cg;
        G[2] = cb;
        G[3] = ha;
        xx = r * cs + x;
        *(G += 4) = xx * 16 + 0x6c00;
        yy = r * sn + y;
        yy = yy * 16 + 0x7100;
        G[1] = YADJ(yy);
        G[2] = -0x57cd;
        G[3] = 0;
        G += 4;
    }
    G[0] = cr;
    G[1] = cg;
    G[2] = cb;
    G[3] = ha;
    xx = x + 0.0f;
    *(G += 4) = xx * 16 + 0x6c00;
    yy = r + y;
    yy = yy * 16 + 0x7100;
    G[1] = YADJ(yy);
    G[2] = -0x57cd;
    G[3] = 0;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = (n + 2) * 2 + 1 + 0x10000000;   /* DMA tag: ID cnt, QWC (n + 2) * 2 + 1 (original lui 0x1000/addu; was + 0x100000c0: QWC 192 too many, found by mipsdiff on call-time state 2026-12-21) */
    ((__int128 *)g_700000d0)[(n + 2) * 2 + 1] = 0;
    *(int *)&((__int128 *)g_700000d0)[(n + 2) * 2 + 1] = 0x70000000;
    G += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100)
        ;
}
