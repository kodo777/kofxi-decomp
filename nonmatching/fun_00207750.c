/* NON-MATCHING best attempt: best 99.2%: no gain; only the tail a2/a3 swap (13 register words + lui a3 order) is left, both loops exact. From the pcode log: the f18 user variable's dmove is gone in the first logged pass (all uses read load temp n230), while the g_menuCtx temp @169 keeps its number because its f40 use is not propagated; n230 > @169 so f18 is coloured first and takes a2. Needed: one f18 use that copy propagation leaves alone, so f18 coalesces into its (lower-numbered) user variable. Unproven leads: the f40 operand carries residue 2b (bit 3 set: possible stack-residue case, ubprobe.py/padscan.py NOT run, agents cannot; human should run them), or copies stop propagating in a block after a variable with a live copy is redefined (seen for x and y). Tried, all 99.2% with the same diff: reuse loop variable h for f18; h=(int)(char *)f18; x=f14; x*=64; the same with (int)(char *) on f14. opt_propagation off is worse (335 words vs 325, n still a temp). */
#include "symbols.h"
#include "perm.h"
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
        /* PERM region: tail a2/a3 swap: f18's uses must not all be propagated from the load temp */
        PERM_RANDOMIZE(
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
        )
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
