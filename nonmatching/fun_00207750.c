/* NON-MATCHING best attempt: no gain: ctx pointer local before tail/inside f18, reversed f1C branch shape, f18 pointer/array/address expressions and hoisting ti load before branch stay 99.2% or worse; f18 temp n230 still colored before g_menuCtx CSE temp. */
/* NON-MATCHING best attempt: no new gain: block-scoped ti initializer, f1c local at top and block-scoped f1c keep 99.2% (1300/1300), no register swap change. */
/* NON-MATCHING best attempt: no new gain: ctx pointer locals, then-block pointer, reversed branch and f1C local/initializer variants stay 99.2% or worse. */
/* NON-MATCHING best attempt: best 99.2%: colorsolve-driven declarations fixed both loops (98.0->99.2): loop counter as fresh first-declared k, x as explicit user var (xx=tern; xx+=64), decl order k; j,i; loop 2 fresh vars (decl x2,y2; u,h,m; y2 computed after m=0; for(;m<8;m++,x2+=64)), h=4 before p/q fixed li s2,4 schedule; tail x=f14*64 before y=(i/2)*96. Remaining only tail: g_menuCtx CSE temp @169 gets a3 not a2 because the f18 load temp (codegen n230) is coloured first and takes a2 (colorsolve: n230 must be created before @169, no cost change does it). Tried: f18 inline, ti=f18 user var before/after ==6 test (copy-propagated, no change). Next: permuter on the tail, or ctx pointer local / different f1C/f20 branch shape */
#include "symbols.h"
#include "menuctx.h"

extern char s_399e84[];
extern char s_399ec0[];
extern char s_399ed8[];
extern char s_399ef0[];
extern unsigned char g_3998e0[];
extern short g_399ede;
extern void FUN_00204480(int a0, int a1, char *a2);
extern void FUN_00204b00(int a0, int a1, int a2, char *a3);
extern void FUN_00204b10(int a0, int a1, int a2);
extern int FUN_002076f0(int c);
extern void FUN_0020b9b0(int a0, int a1, int a2, short *a3);

/* FUN_00207750 0x207750, 1312 bytes */
void FUN_00207750(void)
{
    short sp[6];
    int ti;
    int x2, y2;
    int u, h, m;
    int k;
    int j, i;
    int xx;
    int n;
    int x, y;
    int b, a, c, t;
    unsigned char *p, *q;

    if (g_menuCtx->f54 == 0 && g_menuCtx->f34 < 64) {
        g_menuCtx->f34 += 4;
    } else if (g_menuCtx->f54 != 0 && g_menuCtx->f34 > 0) {
        g_menuCtx->f34 -= 4;
    }
    if (g_menuCtx->f54 == 0 && g_menuCtx->f40 < 128) {
        g_menuCtx->f40 += 8;
    } else if (g_menuCtx->f54 != 0 && g_menuCtx->f40 > 0) {
        g_menuCtx->f40 -= 8;
    }
    FUN_00204480(0, g_menuCtx->f34 - 64, s_399ec0);
    if (g_1dde818 != 0) {
        return;
    }
    if (g_menuCtx->f54 == 0 && g_menuCtx->f38 < 256) {
        g_menuCtx->f38 += 16;
    } else if (g_menuCtx->f54 != 0 && g_menuCtx->f38 > 0) {
        g_menuCtx->f38 -= 16;
    }
    n = g_menuCtx->f38;
    g_399ede = n;
    FUN_00204480(592 - n, 48, s_399ed8);

    k = 1;
    sp[5] = 0;
    sp[0] = 1;
    sp[4] = 64;
    sp[3] = 64;
    for (i = 0; i < 4; i++) {
        xx = (i % 2 != 0) ? 80 : 48;
        b = (i % 2 != 0) ? 144 : 96;
        for (j = 0; j < 8; j++) {
            t = k;
            if (k > 31) {
                t = k - 31;
                sp[0] = 2;
            }
            sp[1] = (t % 4) << 6;
            sp[2] = (t / 4) << 6;
            FUN_0020b9b0(xx, b + (i / 2) * 96, g_menuCtx->f40, sp);
            k++;
            xx += 64;
        }
    }
    h = 4;
    p = g_3998d0;
    q = g_3998e0;
    for (; h < 6; h++) {
        x2 = (h % 2 != 0) ? 80 : 48;
        b = (h % 2 != 0) ? 144 : 96;
        m = 0;
        y2 = b + (h / 2) * 96;
        for (; m < 8; m++, x2 += 64) {
            c = *p;
            u = *q;
            p++;
            q++;
            if (FUN_002076f0(c) == 0) {
                if (c == 254) {
                    continue;
                }
                sp[0] = 2;
                sp[1] = 64;
                sp[2] = 256;
            } else {
                if (u > 31) {
                    u -= 31;
                    sp[0] = 2;
                }
                sp[1] = (u % 4) << 6;
                sp[2] = (u / 4) << 6;
            }
            FUN_0020b9b0(x2, y2, g_menuCtx->f40, sp);
        }
    }
    if (g_menuCtx->f1C == 0) {
        ti = g_menuCtx->f18;
        if (ti == 6) {
            FUN_00204480(480, 388, s_399ea8);
        } else {
            x = g_menuCtx->f14 * 64;
            y = (ti / 2) * 96;
            x += (ti % 2 != 0) ? 80 : 48;
            y += (ti % 2 != 0) ? 144 : 96;
            FUN_0020b9b0(x, y, g_menuCtx->f40, (short *)s_399ef0);
            FUN_00204b10(x + 32, y + 24, (unsigned char)g_menuCtx->f40);
            FUN_00204b00(480, 388, 64, s_399e90);
        }
    } else {
        if (g_menuCtx->f20 != 0) {
            FUN_00204480(352, 388, s_399f14);
        } else {
            FUN_00204480(352, 388, s_399f20);
        }
        FUN_00204480(480, 388, s_399ea8);
    }
    FUN_00204480(480, 388, s_399e84);
}
