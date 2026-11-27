/* NON-MATCHING best attempt: best 98.0%: f1C==0 else-branch written as y=(i/2)*96; x=j*64; x+=(i%2!=0)?80:48; y+=(i%2!=0)?144:96; (products first, ternaries added after) fixed the tail order AND the loop s-register rotation (93.1->98.0). Remaining: tail i/j temps get a1/v1 instead of a3/v0 (lw f18 into a3, f14 into v0), and sll j*64 scheduled later than target (target: sra a0,a3,1 before bgez, sll a1,v0,6 in delay). Tried before: x+tern / tern+x orders (92.4-93.9). Next: use f18/f14 directly without i/j locals, or fresh locals for the tail; permuter candidate */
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
    int n;
    int x, y;
    int b, a, c, t;
    int i, j;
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

    n = 1;
    sp[5] = 0;
    sp[0] = 1;
    sp[4] = 64;
    sp[3] = 64;
    for (i = 0; i < 4; i++) {
        a = (i % 2 != 0) ? 80 : 48;
        b = (i % 2 != 0) ? 144 : 96;
        for (j = 0; j < 8; j++) {
            t = n;
            if (n > 31) {
                t = n - 31;
                sp[0] = 2;
            }
            sp[1] = (t % 4) << 6;
            sp[2] = (t / 4) << 6;
            FUN_0020b9b0(a + j * 64, b + (i / 2) * 96, g_menuCtx->f40, sp);
            n++;
        }
    }
    p = g_3998d0;
    q = g_3998e0;
    for (i = 4; i < 6; i++) {
        a = (i % 2 != 0) ? 80 : 48;
        b = (i % 2 != 0) ? 144 : 96;
        for (j = 0; j < 8; j++) {
            c = *p;
            t = *q;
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
                if (t > 31) {
                    t -= 31;
                    sp[0] = 2;
                }
                sp[1] = (t % 4) << 6;
                sp[2] = (t / 4) << 6;
            }
            FUN_0020b9b0(a + j * 64, b + (i / 2) * 96, g_menuCtx->f40, sp);
        }
    }
    if (g_menuCtx->f1C == 0) {
        if (g_menuCtx->f18 == 6) {
            FUN_00204480(480, 388, s_399ea8);
        } else {
            i = g_menuCtx->f18;
            j = g_menuCtx->f14;
            y = (i / 2) * 96;
            x = j * 64;
            x += (i % 2 != 0) ? 80 : 48;
            y += (i % 2 != 0) ? 144 : 96;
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
