/* NON-MATCHING best attempt: best 98.6%: same length (1308), only reg alloc left: r/p s0/s1 swap (target r=s1,p=s0; r assigned first -> r=s0; p assigned first -> p=s0 but r=s4, 96.0%; decl order and p=(Play*)&g+side make no difference), t0/t1 vs a4/a5 in /60 divide, li v1,8 vs a3 reuse in playback case 3. Fixes that helped this round: DROP the optsweep pragma (opt_dead_code off gave 98.8% but 4 bytes longer, reloads r->st/g_gameMode); playback case 3 as if (in!=0 && (mode!=8 || o0!=0 || o2!=7 || side!=(g^1))) { st=0 } else {...} (fixes else-block placement); g_1dde8c8=p->idx before p->st=0 in record tail (96.5 -> 98.6%). Permuter candidate. */
#include "symbols.h"

typedef struct Rec33b4f0 {
    unsigned char st;
    unsigned short idx;
    unsigned short buf[1];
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

/* FUN_0033b4f0 0x33B4F0, 1312 bytes */
int FUN_0033b4f0(int side, int in)
{
    Play33b4f0 *p;
    Rec33b4f0 *r;
    int *m;
    int flag;
    int v;
    int t;
    int u;

    r = (Rec33b4f0 *)(&g_9e8b10 + side * 0x4B4);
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
                if (p->p4[0] < p->idx) {
                    p->st = 0;
                }
            }
            break;
        }
        return in;
    }
}
