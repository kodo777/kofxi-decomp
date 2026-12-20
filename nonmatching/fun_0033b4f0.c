/* NON-MATCHING best attempt: no gain beyond 98.7%: reviewed r as codegen temp n51 vs p user var n37; no source form found to make r a front-end CSE var or p a later codegen temp while keeping prologue address computations; s0/s1 swap unchanged. */
/* NON-MATCHING best attempt: no new gain: p-first declaration, p/r assignment order, indexed array forms and char*+side*sizeof all keep 98.7% or worse; s0/s1 swap unchanged. */
/* NON-MATCHING best attempt: best 98.7%: unchanged. Only r/p s0/s1 colouring (+sq s0 slot, li 8 a3 vs v1) left. explain: r's address is a codegen temp n51 (addu after the mult by 1204), numbered after every user var/CSE var, so it is always coloured before var p (n37). Tried this round: opt_propagation off (no change), opt_common_subs off (82.8), p as macro (84.8), second p-expression occurrence (p becomes CSE var @98 = n45, still < 51, same 98.7), p via char*+side*12 (same), r via int off local (same). To win p must be a codegen temp created after n51 or r a front-end var; no C form found. Next: permuter only. */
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
