/* NON-MATCHING best attempt: best 89.9%: s0/s1 (r/p ptr) reg swap (target r=s1,p=s0; decl order swap shifts side/in regs), 'in' tested raw (beqzl s2) vs ours andi, record-branch tail switch(p->st){3,0} lowers differently (target reaches shared tail via a2 reuse), g_1dde8e0 lb/sw. Fixes that helped: switch(st){case 0;case 3} in playback branch (72->90%), int t/u temps with (unsigned short) casts */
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

extern int g_1dde8e0;
extern char g_9e8b10, g_9e8af0;
extern void FUN_003054d0();
extern void FUN_00302ae0(char *a, int b, int c, int d);
extern char s_3d2778[];
extern char s_404df0[];
extern char s_404e18[];
extern char s_404e20[];
extern char s_404e30[];

/* FUN_0033b4f0 0x33B4F0, 1312 bytes */
unsigned short FUN_0033b4f0(int side, unsigned short in)
{
    Rec33b4f0 *r = (Rec33b4f0 *)(&g_9e8b10 + side * 0x4B4);
    Play33b4f0 *p = (Play33b4f0 *)(&g_9e8af0 + side * 12);
    int *m;
    int flag;
    unsigned short v;
    int t;
    int u;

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
        case 1:
            if ((unsigned short)in == 0) {
                if (g_gameMode == 8) {
                    FUN_003396f0(side * 0x170 + 0x20, 16, s_404e18, 0);
                }
                return in;
            }
            r->st = 2;
        case 2:
            v = in;
            if (!flag && (v & 0xC)) {
                v = v ^ 0xC;
            }
            r->buf[r->idx] = v;
            r->idx++;
            if (r->idx >= 600) {
                r->idx = 599;
                r->st = 0;
                g_9e95c0 = 9;
                FUN_003054d0();
            }
            if (g_gameMode == 8) {
                g_1dde8e0 = 0;
                FUN_003396f0(side * 0x170 + 0x20, 16, s_404e20, 0);
                FUN_003396f0(side * 0x170 + 0xE0, 16, s_404df0+ (10 - r->idx / 60) * 3, (signed char)g_1dde8e0);
            }
            return in;
        default:
            switch (p->st) {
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
                    in = (unsigned short)(t & 0x3F00) | (u & 0xFF);
                    p->idx++;
                    g_1dde8c8 = p->idx;
                    if (p->p8[1] < g_1dde8c8) {
                        p->idx = p->p8[1];
                        p->st = 0;
                        g_1dde8c8 = p->idx;
                        p->idx = 0;
                    }
                }
                break;
            case 0:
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
            if (in == 0 || (g_gameMode == 8 && g_9bd590 == 0 && g_practice.o0 == 0 && g_practice.o2 == 7 && side == (g_9e9748 ^ 1))) {
                if (g_gameMode == 8) {
                    FUN_00302ae0(s_3d2778, side * 0x170 + 0x20, 16, 8);
                }
                t = p->p4[p->idx + 1];
                u = t;
                if (!flag && ((unsigned short)t & 0xC)) {
                    u = (unsigned short)(t ^ 0xC);
                }
                in = (unsigned short)(t & 0x3F00) | (u & 0xFF);
                p->idx++;
                if (p->p4[0] < p->idx) {
                    p->st = 0;
                }
            } else {
                p->st = 0;
            }
            break;
        }
        return in;
    }
}
