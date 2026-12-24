/* NON-MATCHING best attempt: best 99.0%: declaring s4 before s3s fixes the s3/s4 swap once (g_9bc8b0-g_9bc8a4)/2 has its own short (half, not the reused switch var s2) and h is declared last: 46 -> 35 differing words, 98.8->99.0. Left: h s2 vs target s1, with switch var s2/half/y s1 vs target s2 (one swap); clamp g_9bd9b8 += a1: lui v0 vs v1 and move a0,zero scheduled before the lh. Tried and worse: opt_propagation off (131 words, 8 too long, extra f21 save; h stays a codegen temp), short s2 = s3s + s2 (59 words, addu into v0), short half += s3s (95.3%, 4 words short: no re-extension before addu, so y must stay int). colorsolve: h temp n58 (degree 213) must be coloured before y addu n273 (degree 27, k 25) and half n237. Untried: lower the degree of y below 25 so it leaves simplify earlier; a0=0 after g_9bd9b8 += a1; permuter from this source */
/* 95.5%: gfx_addSpriteEntryEx a2 is short (unsigned short added andi zero-extends),
 * second/third call y-arg is an int temp (target addu s2 then sign-extends per call).
 * Left: h s1/s2 colouring vs switch var; flag in v0 not a1; `if (!(fba&4)) flag=0`
 * gives bnezl+copied lb (target beqzl to join with move in slot; ternary folds to sltu);
 * clamp a0=0 scheduled before lh g_9bd9b8; 0x40/0x80 arg-store order in calls 2/3. */
#include "symbols.h"
#include "perm.h"

typedef struct { char pad0[0x10]; short f10; char pad12[4]; short f16; char pad18[0xa0]; unsigned char fb8; char padb9; signed char fba; } Hud;
typedef struct { char pad[0x10]; Hud *h; } HudOwner;
typedef struct { char pad[0x4ec]; short s4ec; short s4ee; } Memb;
typedef struct { int count; char *ents; } L;

extern Memb *side_getMemberField10(int side, int member);
extern void gfx_addSpriteEntryEx(L *l, short a1, short a2, short a3, float f0,
                         short t0, short t1, short t2, short t3,
                         unsigned short p0, unsigned short p1, unsigned char p2,
                         float f1, float f2,
                         unsigned short p3, unsigned short p4,
                         int p5, int p6, int p7, int p8,
                         short p9, short p10, short p11,
                         short p12, short p13, short p14, int p15);
extern void gfx_drawSpriteList(char *a, char *p, unsigned n, float x, float y, float z);
extern char s_364290[];
extern short g_9bd9b8;
extern signed char g_9bcec8;
extern unsigned char g_9bcec0;
extern short g_364ca0[][9];
extern unsigned char g_9bda50;
extern short g_9bda62, g_9bda64, g_9bda68;
extern volatile short g_9bda66;
extern float g_9bc8a0, g_9bc8a4, g_9bc8a8, g_9bc8b0;

/* FUN_00190f30 0x190F30, 2192 bytes */
void FUN_00190f30(HudOwner *owner)
{
    int col = 0x80fcb212;
    char buf[584];
    L l;
    int i, j;
    signed char s3 = 0;
    short a1;
    short a0;
    short s4, s3s, half, s2;
    int y;
    int flag;
    Hud *h;

    h = owner->h;
    l.ents = buf;
    l.count = 0;
    if (!(g_1d4d918 & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                Memb *m = side_getMemberField10(i, j);
                if (m) {
                    short v = m->s4ec;
                    /* PERM region: clamp g_9bd9b8 += v: lui v0 vs v1, move a0,zero before the lh; h s2 vs s1 */
                    PERM_RANDOMIZE(
                    if (v) {
                        if (i) g_9bd9b8 -= v;
                        else g_9bd9b8 += v;
                    }
                    if (g_9bd9b8 < -89) g_9bd9b8 = -90;
                    if (g_9bd9b8 >= 90) g_9bd9b8 = 90;
                    )
                    if (s3 < m->s4ee) s3 = m->s4ee;
                    m->s4ec = 0;
                    m->s4ee = 0;
                    if (s3) {
                        g_9bcec8 = 0;
                        g_9bcec0 = s3;
                    }
                }
            }
        }
    }
    if (g_9bcec8 >= 0) a0 = g_364ca0[g_9bcec0][g_9bcec8++];
    else a0 = 0;
    if (a0 == 100) {
        g_9bcec8 = -1;
        a0 = 0;
        g_9bcec0 = 0;
    }
    if (g_9bcec8 == -1 && (g_1d4d918 & 0x100)) {
        switch (g_9bda50) {
        case 0:
            s2 = 90;
            break;
        case 1:
            s2 = -90;
            break;
        case 2: {
            int t = g_9bdb10 & 3;
            if (t == 3) s2 = 0;
            else if (t == 1) s2 = -90;
            else s2 = 90;
            break;
        }
        case 3:
            break;
        }
        a1 = s2 - g_9bd9b8;
        if (a1 >= 4) a1 = 4;
        else if (a1 < -3) a1 = -4;
        a0 = 0;
        g_9bd9b8 += a1;
    }
    h->f10 = g_9bd9b8 + a0;
    g_9bda66 = g_9bda60;
    if ((g_1d4d918 & 4) && !(g_1d4d918 & ~7) && g_9bda62 >= 0) {
        g_9bda68++;
        if (!(g_9ba208 & 0x10)) {
            g_9bda62--;
            if (g_9bda62 < 0) {
                g_9bda62 = g_9bda64;
                g_9bda60--;
            }
            if (g_9bda60 < 0) {
                g_1d4d918 |= 0x40000;
                g_9bda60 = 0;
            }
        }
    }
    g_415c60 = g_9bda60;
    if (g_9bda66 != g_9bda60) {
        if (g_9bda60 < 11) h->fb8 = 32;
        else h->fb8 = 16;
    }
    switch (h->fb8) {
    case 0:
        director_createCtrlTask(37, 1, 2);
        h->fb8 = 1;
    case 1:
        if (director_isCtrlDone(37, 2)) {
            if (g_9bda60 < 11) h->fb8 = 32;
            else h->fb8 = 16;
        }
        break;
    case 16:
        if (g_9bda60 % 10 == 9) director_createCtrlTask(39, 1, 2);
        else director_createCtrlTask(41, 1, 2);
        h->fb8 = 17;
        break;
    case 17:
        break;
    case 32:
        if (g_9bda60 % 10 == 9) director_createCtrlTask(40, 1, 2);
        else director_createCtrlTask(42, 1, 2);
        h->fb8 = 33;
        break;
    case 33:
        break;
    }
    if (g_9bd9b8 > 0) col = 0x80ff0000;
    if (g_9bd9b8 < 0) col = 0x800000ff;
    s4 = g_9bc8a0;
    s3s = g_9bc8a4;
    half = (g_9bc8b0 - g_9bc8a4) / 2.0f;
    flag = 1;
    if (g_9bda60 < 11 && !(g_1d4d918 & 0x10100)) {
        if (!(h->fba & 4)) goto off;
    inc:
        h->fba++;
    }
    if (g_9bc8a8 == 0.0f) flag = 0;
    if (flag) {
        if (g_settings.opt3 == 1) {
            gfx_addSpriteEntryEx(&l, 1, s4, s3s, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f,
                         128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, h->f10, 8192);
            y = s3s + half;
            gfx_addSpriteEntryEx(&l, 1, s4, y, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f,
                         128, 128, col, col, col, col, 64, 0, 0, 0, 0, h->f10, 8192);
            gfx_addSpriteEntryEx(&l, 3, s4, y, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f,
                         128, 128, -1, -1, -1, -1, 64, 0, 0, 0, 0, h->f10, 0);
        } else {
            gfx_addSpriteEntryEx(&l, 1, s4, s3s, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f,
                         128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, 0, 8192);
        }
    }
    h->f16 += 4;
    if (h->f16 >= 0) h->f16 = 0;
    gfx_drawSpriteList(s_364290, buf, l.count, 0.0f, 0.0f, g_9bc8a8);
    return;
off:
    flag = 0;
    goto inc;
}
