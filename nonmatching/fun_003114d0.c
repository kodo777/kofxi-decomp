/* NON-MATCHING best attempt: best 94.2%: pass-4 retry: with one g_sides symbol CW shares one lui for the two index bytes (b28 of sides 1 and 0), the target has one lui per byte and loads both before the bases. Tried index temps first (u8/int), member[i].s08, (&g_sides[1].b28)[0], char-base forms: no change | earlier: flags loop fixed (o/m computed before j<b05 check, flags[i][j] stored then re-read), cnt/win decl swapped, pos compare as pos[0]>pos[1]. Left: side lookups (target lbu g_9bddc0 first but computes g_9bdca4 addr first; tried x-first, y-first, S32 array form - none interleave), tie-break win compare (target bnel+sltu delay; 'if (win0!=win1) return win0!=0' gave beql, worse) */
#include "symbols.h"

extern short g_9bd9b8;
extern unsigned char g_9bdaa0;

#define TIE() \
    if (g_9bd9b8 == 0) { \
        if (win[0] == win[1]) return 2; \
        return win[0] != 0; \
    } \
    if (g_9bd9b8 > 0) return 0; \
    return g_9bd9b8 < 0 ? 1 : 2

/* FUN_003114d0 0x3114D0, 1392 bytes */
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
            if (pos[1] > pos[0]) return 1;
            return 2;
        } else {
            short y = *(short *)((char *)&g_sides[1].member[0].s08 + (g_sides[1].b28 << 5));
            short x = *(short *)((char *)&g_sides[0].member[0].s08 + (g_sides[0].b28 << 5));
            if (x > y) return 0;
            if (y > x) return 1;
            return 2;
        }
    }
    if (g_settings.playStyle != 0) {
        int y = *(short *)((char *)&g_sides[1].member[0].s08 + (g_sides[1].b28 << 5));
        short x = *(short *)((char *)&g_sides[0].member[0].s08 + (g_sides[0].b28 << 5));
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
