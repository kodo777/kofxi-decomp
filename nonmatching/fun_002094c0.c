/* NON-MATCHING best attempt: best 98.1%: only load order/reg alloc in 0x4000 branch (f64 loaded before f20 in target, ours hoists f20 into a0); tried temporaries, reordered sums, inline */
#include "symbols.h"
#include "menuctx.h"

extern void FUN_002054b0(void);
extern void FUN_00205250(void);
extern void FUN_00205510(void);
extern void FUN_00205650(void);
extern void FUN_00205800(int a, int b);
extern void FUN_0014e3f0(int, int);
extern void FUN_002041d0(int);
extern int FUN_00156380(int);
extern unsigned char FUN_00342af0(int a, int b, int c);
extern unsigned char FUN_00342b80(int a, int b, int c);

extern unsigned short g_9bea26;
extern unsigned short g_9bf242;
extern void FUN_00208cf0(void);
#define PAD0 (*(unsigned short *)((char *)&g_9bea20 + g_9e9480 * 12))
#define PAD2 (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12))
#define PAD6 (*(unsigned short *)((char *)&g_9bea26 + g_9e9480 * 12))
#define F24 (*(int *)((char *)g_menuCtx + 0x24))
#define F6C (*(unsigned short *)((char *)g_menuCtx + 0x6c))

/* FUN_002094c0 0x2094C0, 624 bytes */
void FUN_002094c0(void)
{
    unsigned char old;
    unsigned int p;

    F24 = 0;
    F24 = PAD0 & 0x800;
    FUN_002054b0();
    old = g_menuCtx->f68;
    g_menuCtx->f68 = FUN_00342af0(3, old, PAD6);
    if (old == g_menuCtx->f68) {
        if (FUN_00342b80(3, 1, PAD6) != 1) {
            if (F24 != 0) {
                FUN_00205650();
            } else {
                FUN_00205510();
            }
        }
    }
    p = PAD2;
    if (p & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002041d0(1);
        FUN_00156380((int)FUN_00208cf0);
    } else if (p & 0x4000) {
        MenuCtx *c;
        int r, x, y, z, t;
        unsigned short v;
        FUN_0014e3f0(0x13e, 0);
        c = g_menuCtx;
        r = c->f5C;
        x = c->f65;
        y = c->f64;
        v = *(unsigned short *)((char *)c + 0x6c);
        t = c->tbl[r * 16 + x];
        z = *(int *)((char *)c + 0x20);
        *(unsigned short *)((char *)&g_9bf242 + r * 0x400 +
            (z * 256 + y + t * 16) * 2) = v;
        FUN_00205250();
        FUN_002054b0();
        FUN_002041d0(1);
        FUN_00156380((int)FUN_00208cf0);
    }
    if (PAD2 & 1) {
        FUN_00205800(g_menuCtx->f65, g_menuCtx->f64 + 1);
        FUN_0014e3f0(0x126, 0);
        FUN_00205250();
    }
}
