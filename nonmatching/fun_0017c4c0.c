/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order reverse gives 94.52% (was 94.03% as saved); best 94.1%: structure identical, only s-reg permutation left (target s1=sub s2=a/in/i*2 s3=i*2 s4=entry s5=xx/k; ours s1=a/in/xx/k s2=entry s3=sub s4/s5=i*2) plus k-loop arg schedule. Tried this round: static inline drawText(x,y,str) wrapper for the loop calls 89.5% (inline args evaluated right-to-left, extra sext of x); local declaration order i/s/in/t/e/xx/k no change 94.1%; e->s. member access without s pointer local 93.9%. Untried: register keyword, k as int/short, pointer locals for &g_363888[i]/&g_363890[i], permuter. Earlier: y offset as static inline short calcY() computed once for both header calls and calcY(g_363890[i]+6) in the loop fixed size (2864) and the ternary/sext shape; slti at vs v0 in case 0x11 left. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_NameEntryInsertRecord FUN_0017cff0_shared_h
#define scene_NameEntryCheckBannedName FUN_0017d260_shared_h
#include "symbols.h"
#undef scene_NameEntryInsertRecord
#undef scene_NameEntryCheckBannedName

typedef struct {
    unsigned char state;   /* +0x24 of the entry */
    char pad1;
    char ch[4];
    char pad6[0x14];
    short pos;             /* +0x1a */
    short sel;
    short v1e;
    short timer;           /* +0x20 */
    short x;
    short v24;
    char pad26[6];
} NameSub;

typedef struct {
    int pad0;
    unsigned flags;
    char pad8[0x1c];
    NameSub s;
} NameEnt;                 /* 80 bytes */

extern NameEnt g_9bb6d0[];
extern unsigned short g_9bb6b0[];
extern short g_9bb810[];
extern short g_363888[];
extern short g_363890[];
extern char g_3638f0[];
extern char g_363930[][8];
extern char s_366210[];
extern char s_366138[];
extern unsigned char g_92ec56[];
extern unsigned char g_92ecd6[];
extern unsigned char g_92ed56[];
extern unsigned char g_92edf6[];
extern unsigned char g_92ee96[];
extern void FUN_0014e3f0(int, int);
extern void scene_NameEntryInsertRecord(int);
extern void FUN_0017d2e0(void);
extern int scene_NameEntryCheckBannedName(char *);

static inline short calcY(short y)
{
    short off = g_9cb280 ? 8 : 20;
    y += off;
    if (g_sceneId == 780) y += 16;
    return y;
}

/* FUN_0017c4c0 0x17C4C0, 2864 bytes */
void FUN_0017c4c0(int a)
{
    unsigned char k;
    short xx;
    int t;
    unsigned short in;
    NameEnt *e;
    unsigned char i;
    NameSub *s;

    i = a;
    e = &g_9bb6d0[i];
    s = &e->s;
    if (e->flags & 2) {
        s->state = 0x20;
        e->flags &= ~2;
    }
    FUN_0017d2e0();

    switch (s->state) {
    case 0:
        scene_NameEntryInsertRecord(a);
        s->state = 0x10;
    case 0x10:
        s->x = (a & 0xff) * 320 + 114;
        s->v24 = -4;
        s->ch[0] = 0;
        s->ch[1] = 60;
        s->ch[2] = 60;
        s->ch[3] = 60;
        s->pos = 0;
        s->sel = 0;
        g_9bb810[i] = 1200;
        s->v1e = 30;
        e->flags = 0;
        s->state = 0x11;
        break;
    case 0x11:
        in = g_9bb6b0[i];
        if (in & 2) {
            FUN_0014e3f0(0x125, 0);
            if (++s->sel > 62) {
                if (s->pos < 3) {
                    s->sel = 0;
                } else {
                    s->sel = 61;
                }
            }
        }
        if (in & 1) {
            unsigned char lim;
            FUN_0014e3f0(0x125, 0);
            s->sel--;
            lim = 61;
            if (s->pos < 3) lim = 0;
            if (s->sel < lim) s->sel = 62;
        }
        if (in & 0x1f00) {
            switch (s->sel) {
            case 61:
                FUN_0014e3f0(0x13e, 0);
                s->ch[s->pos] = 60;
                s->pos--;
                if (s->pos < 0) s->pos = 0;
                break;
            case 62:
                FUN_0014e3f0(0x126, 0);
                s->sel = 60;
                s->state = 0x20;
                break;
            default:
                FUN_0014e3f0(0x126, 0);
                s->pos++;
                if (s->pos >= 3) s->sel = 62;
                break;
            }
        }
        break;
    case 0x20: {
        char buf[4];
        unsigned char p = s->pos;
        for (; p < 4; p++) {
            s->ch[p] = 60;
        }
        for (p = 0; p < 4; p++) {
            if ((unsigned)(s->ch[p] - 61) < 2) s->ch[p] = 60;
        }
        buf[0] = g_3638f0[s->ch[0]];
        buf[1] = g_3638f0[s->ch[1]];
        buf[2] = g_3638f0[s->ch[2]];
        buf[3] = 0;
        switch ((signed char)scene_NameEntryCheckBannedName(buf)) {
        case 0:
        case 1:
            s->ch[0] = 10;
            s->ch[1] = 14;
            s->ch[2] = 5;
            break;
        case 2:
            break;
        }
        s->state = 0x21;
    }
    case 0x21: {
        unsigned char v = g_9bda58[i];
        if (v & 1) {
            if (g_gameMode == 4) {
                t = g_9bb828[i] * 16;
                g_92edf6[t] = g_3638f0[s->ch[0]];
                g_92edf6[t + 1] = g_3638f0[s->ch[1]];
                g_92edf6[t + 2] = g_3638f0[s->ch[2]];
                g_92edf6[t + 3] = 0;
            } else if (g_gameMode == 2) {
                t = g_9bb828[i] * 16;
                g_92ed56[t] = g_3638f0[s->ch[0]];
                g_92ed56[t + 1] = g_3638f0[s->ch[1]];
                g_92ed56[t + 2] = g_3638f0[s->ch[2]];
                g_92ed56[t + 3] = 0;
            } else {
                t = g_9bb828[i] * 16;
                g_92ee96[t] = g_3638f0[s->ch[0]];
                g_92ee96[t + 1] = g_3638f0[s->ch[1]];
                g_92ee96[t + 2] = g_3638f0[s->ch[2]];
                g_92ee96[t + 3] = 0;
            }
        }
        if (v & 2) {
            if (g_gameMode == 6) {
                t = g_9bb820[i] * 12;
                g_92ec56[t] = g_3638f0[s->ch[0]];
                g_92ec56[t + 1] = g_3638f0[s->ch[1]];
                g_92ec56[t + 2] = g_3638f0[s->ch[2]];
                g_92ec56[t + 3] = 0;
            } else {
                t = g_9bb820[i] * 12;
                g_92ecd6[t] = g_3638f0[s->ch[0]];
                g_92ecd6[t + 1] = g_3638f0[s->ch[1]];
                g_92ecd6[t + 2] = g_3638f0[s->ch[2]];
                g_92ecd6[t + 3] = 0;
            }
        }
        e->flags |= 8;
        e->flags |= 4;
        s->timer = 180;
        s->state = 0x30;
        break;
    }
    case 0x30:
        s->timer--;
        if (s->timer < 0) {
            s->state = 0x20;
            g_9bda58[i] &= 0xfe;
            g_9bda58[i] |= 4;
            g_9bda58[i] &= 0xfd;
            g_9bda58[i] |= 8;
            return;
        }
        break;
    }

    if (!(e->flags & 8)) {
        s->ch[s->pos] = s->sel;
    }
    xx = calcY(g_363890[i]);
    gfx_drawString(g_363888[i], xx, 17.0f, 512.0f, s_366210, g_9bd538, 0, 1, -1, 0);
    gfx_drawString(g_363888[i] + 80, xx, 17.0f, 512.0f, s_366138, g_9bd538, 0, 1, -1, 0);

    for (k = 0; k < 4; k++) {
        if (k == s->pos) {
            if (e->flags & 1) {
                gfx_drawString(g_363888[i] + 96 + k * 16, calcY(g_363890[i] + 6), 17.0f, 512.0f, g_363930[s->ch[k]], g_9bd538, 0, 1, -1, 0);
            }
        } else {
            gfx_drawString(g_363888[i] + 96 + k * 16, calcY(g_363890[i] + 6), 17.0f, 512.0f, g_363930[s->ch[k]], g_9bd538, 0, 1, -1, 0);
        }
    }

    if (!(e->flags & 4)) {
        g_9bb810[i]--;
        if (g_9bb810[i] < 0) {
            e->flags |= 2;
            e->flags |= 4;
        }
        if ((unsigned)g_9bda70 % 5 == 0) {
            e->flags ^= 1;
        }
    } else {
        e->flags |= 1;
    }
}

