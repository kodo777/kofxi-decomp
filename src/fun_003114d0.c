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

/* side_judgeMatchWinner 0x3114D0, 1392 bytes */
#pragma push
#pragma opt_rebuildconditionals off
#pragma opt_dead_assignments off
/* desc: Judges the winning side of a match from the members' remaining values and win flags per play style, returning 0 or 1 for
 * the winning side or 2 for a draw. */
int side_judgeMatchWinner(void)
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
            unsigned char o0 = g_sides[0].b28;
            short y = g_sides[1].member[g_sides[1].b28].s08;
            short x = g_sides[0].member[o0].s08;
            if (x > y) return 0;
            return y > x ? 1 : 2;
        }
    }
    if (g_settings.playStyle != 0) {
        unsigned char o0 = g_sides[0].b28;
        int y = g_sides[1].member[g_sides[1].b28].s08;
        short x = g_sides[0].member[o0].s08;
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
