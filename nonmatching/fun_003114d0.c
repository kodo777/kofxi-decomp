/* NON-MATCHING best attempt: best 95.6%: pragma opt_rebuildconditionals off (94.0) + ternary returns 'return pos[1]>pos[0]?1:2' / 'return y>x?1:2' for sections A/B (95.0, tails now li2/li1/b epi+4) + tie-break as a do{}while(0) macro with 'if (win[0]==win[1]) return 2; return win[0]!=0;' (95.6, same length, all 3 tie copies and every branch match). Only diff left: the side-HP lookups in sections B (opt3==0,playStyle!=0) and C: target loads both b28 bytes (side1 then side0, separate lui each) before the bases, then side0 addr/lh first, sll v1,a1 (new reg) for side1; ours builds side1 byte+base+addu first, sll a1,a1 in place. Byte temps (unsigned char o0/o1) and x/y source order: identical output; 'y < x' operand swap: worse (95.5). Untried: int byte temps used twice, pointer temps short *p0/p1, short-array view indexed b28*16, register keyword */
#include "symbols.h"

extern short g_9bd9b8;
extern unsigned char g_9bdaa0;

#define TIE() do { \
    if (g_9bd9b8 == 0) { \
        if (win[0] == win[1]) return 2; \
        return win[0] != 0; \
    } \
    if (g_9bd9b8 > 0) return 0; \
    return g_9bd9b8 < 0 ? 1 : 2; \
} while (0)

static inline short sideHp(int s)
{
    return g_sides[s].member[g_sides[s].b28].s08;
}

/* FUN_003114d0 0x3114D0, 1392 bytes */
#pragma push
#pragma opt_rebuildconditionals off
int FUN_003114d0(void)
{
    short pos[4];
    short neg[4];
    unsigned char flags[4][3];
    unsigned char cnt[4];
    unsigned char win[4];
    int i, j, r;

    if (g_settings.opt3 == 0) {
        if (g_settings.playStyle == 0) {
            pos[3] = 0; pos[2] = 0; pos[1] = 0; pos[0] = 0;
            neg[3] = 0; neg[2] = 0; neg[1] = 0; neg[0] = 0;
            for (i = 0; i < g_9bdaa0; i++) {
                for (j = 0; j < g_sides[i].b05; j++) {
                    short v = g_sides[i].member[j].s08;
                    if (v >= 0) {
                        pos[i] += v;
                    } else {
                        neg[i] += 1;
                    }
                }
            }
            if (neg[0] == g_sides[0].b05 && neg[1] == g_sides[1].b05) return 2;
            if (neg[0] == g_sides[0].b05) return 1;
            if (neg[1] == g_sides[1].b05) return 0;
            if (g_sides[0].b05 < g_sides[1].b05) {
                if (pos[0] > 0) return 0;
            }
            if (g_sides[1].b05 < g_sides[0].b05) {
                if (pos[1] > 0) return 1;
            }
            if (pos[0] > pos[1]) return 0;
            return pos[1] > pos[0] ? 1 : 2;
        } else {
            unsigned char o1 = g_sides[1].b28;
            unsigned char o0 = g_sides[0].b28;
            short x = g_sides[0].member[o0].s08;
            short y = g_sides[1].member[o1].s08;
            if (x > y) return 0;
            return y > x ? 1 : 2;
        }
    }
    if (g_settings.playStyle != 0) {
        int y = sideHp(1);
        short x = sideHp(0);
        if (x < 0 && (short)y < 0) return 2;
        if (x < 0) return 1;
        if ((short)y < 0) return 0;
        if (g_9bd9b8 > 0) return 0;
        return g_9bd9b8 < 0 ? 1 : 2;
    }
    for (i = 0; i < g_9bdaa0; i++) {
        for (j = 0; j < 3; j++) flags[i][j] = 0;
        cnt[i] = 0;
        win[i] = 0;
    }
    for (i = 0; i < g_9bdaa0; i++) {
        for (j = 0; j < 3; j++) {
            unsigned char o = (&g_sides[i].b28)[j];
            int *m = g_sides[i].memberPtr[o];
            if (j < g_sides[i].b05) {
                if (m) {
                    flags[i][j] = *((unsigned char *)m[4] + 0x4f0) & 0x80;
                    if (flags[i][j] && o == g_sides[i].b01) win[i] = flags[i][j];
                } else {
                    flags[i][j] = 0;
                }
            } else {
                flags[i][j] = 0x80;
            }
        }
    }
    for (i = 0; i < g_9bdaa0; i++) {
        for (j = 0; j < 3; j++) {
            if (flags[i][j]) cnt[i]++;
        }
    }
    if (cnt[0] != cnt[1]) {
        if (cnt[0] < cnt[1]) {
            if (cnt[1] >= 3) return 0;
            TIE();
        } else {
            if (cnt[0] >= 3) return 1;
            TIE();
        }
    } else {
        if (cnt[0] >= 3) return 2;
        TIE();
    }
}
#pragma pop
