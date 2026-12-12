/* NON-MATCHING best attempt: best 98.7%: group-D rule fully satisfied (branch layout, every branch-likely/copied slot incl. the mode!=8 bnel into the shared st=0 tail, matches); NOT a delay-slot difference. Left: pure colouring: r/p s0/s1 swap (target p=s0,r=s1), and li 8 into a3 (reuse of the top g_gameMode==8 constant vreg) vs fresh v1 in playback case 3. This round: Rec as 0x4B4 struct with buf[600] and r=(Rec*)&g+side (same code), tail compare as p->idx > p->p4[0] fixed the lw/lhu v0/v1 order (98.6->98.7). No effect: flag declared first, decl order. Worse: p assigned before r (96.0, p=s4), r as macro expression (91.5, not hoisted), r=&g; r+=side (96.5). Next: permuter on register colouring, or ubprobe.py residue check (register-only near miss). */
#include "symbols.h"

typedef struct Rec33b4f0 {
    unsigned char st;
    unsigned short idx;
    unsigned short buf[600];
} Rec33b4f0;

typedef struct Play33b4f0 {
    unsigned char st;
    unsigned short idx;
    unsigned short *p4;
    unsigned short *p8;
} Play33b4f0;

extern volatile int g_1dde8e0;
extern char g_9e8b10, g_9e8af0;
extern void pause_open();
extern void gfx_drawUiPart(char *a, int b, int c, int d);
extern char s_3d2778[];
extern char s_404df0[];
extern char s_404e18[];
extern char s_404e20[];
extern char s_404e30[];

/* practice_drawInputDisplay 0x33B4F0, 1312 bytes */
int practice_drawInputDisplay(int side, int in)
{
    int flag;
    int *m;
    Rec33b4f0 *r;
    Play33b4f0 *p;
    int v;
    int t;
    int u;

    r = (Rec33b4f0 *)&g_9e8b10 + side;
    p = (Play33b4f0 *)&g_9e8af0 + side;
    if (side >= 2) {
        return in;
    }
    if (g_9e9478 & 0xFF000000) {
        return in;
    }
    m = g_sides[side].memberPtr[g_sides[side].b03];
    if (m == 0) {
        return in;
    }
    flag = (((unsigned char *)m[4])[0x8C] & 2) != 0;
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        switch (r->st) {
        case 0:
            break;
        case 1:
            if ((unsigned short)in == 0) {
                if (g_gameMode == 8) {
                    FUN_003396f0(side * 0x170 + 0x20, 16, s_404e18, 0);
                }
                return in;
            }
            r->st = 2;
        case 2:
            v = (unsigned short)in;
            if (!flag && (v & 0xC)) {
                v = (unsigned short)(v ^ 0xC);
            }
            r->buf[r->idx] = v;
            r->idx++;
            if (r->idx >= 600) {
                r->idx = 599;
                r->st = 0;
                g_9e95c0 = 9;
                pause_open();
            }
            if (g_gameMode == 8) {
                g_1dde8e0 = 0;
                FUN_003396f0(side * 0x170 + 0x20, 16, s_404e20, 0);
                FUN_003396f0(side * 0x170 + 0xE0, 16, s_404df0+ (10 - r->idx / 60) * 3, (signed char)g_1dde8e0);
            }
            return in;
        }
        {
            switch (p->st) {
            case 0:
                break;
            case 3:
                if (r->st == 0 && g_gameMode == 8) {
                    FUN_003396f0(side * 0x170 + 0x20, 16, s_404e30, 0);
                }
                if (in != 0) {
                    p->st = 0;
                } else {
                    t = p->p8[p->idx + 2];
                    u = t;
                    if (!flag && ((unsigned short)t & 0xC)) {
                        u = (unsigned short)(t ^ 0xC);
                    }
                    in = (unsigned short)((unsigned short)(t & 0x3F00) | (u & 0xFF));
                    p->idx++;
                    g_1dde8c8 = p->idx;
                    if (p->p8[1] < g_1dde8c8) {
                        p->idx = p->p8[1];
                        g_1dde8c8 = p->idx;
                        p->st = 0;
                        p->idx = 0;
                    }
                }
                break;
            }
            return in;
        }
    } else {
        switch (p->st) {
        case 0:
            if (in != 0 && g_9bd590 == 0 && g_gameMode == 8 && g_practice.o0 == 0 && g_practice.o2 == 7 && side == (g_9e9748 ^ 1)) {
                return 0;
            }
            break;
        case 3:
            if (in != 0 && (g_gameMode != 8 || g_practice.o0 != 0 || g_practice.o2 != 7 || side != (g_9e9748 ^ 1))) {
                p->st = 0;
            } else {
                if (g_gameMode == 8) {
                    gfx_drawUiPart(s_3d2778, side * 0x170 + 0x20, 16, 8);
                }
                t = p->p4[p->idx + 1];
                u = t;
                if (!flag && ((unsigned short)t & 0xC)) {
                    u = (unsigned short)(t ^ 0xC);
                }
                in = (unsigned short)((unsigned short)(t & 0x3F00) | (u & 0xFF));
                p->idx++;
                if (p->idx > p->p4[0]) {
                    p->st = 0;
                }
            }
            break;
        }
        return in;
    }
}
