/* NON-MATCHING best attempt: best 91.7%: stuck on side1 x/y lookup lui/addiu scheduling (g_9bdca4/g_9bdeec/g_9bdb78 as separate scalars), third-branch (int)y with (short) casts, and flags loop (target hoists b05 into a1, no beqz-at-nop; uses lbu a0,0(a0) re-read of flag); tie-break tail triplicated via macro OK */
#include "symbols.h"

typedef struct S32 { short s; char pad[30]; } S32;

extern short g_9bd9b8;
extern unsigned char g_9bdaa0;
extern unsigned char g_9bdd9d;
extern unsigned char g_9bddc0;
extern S32 g_9bdca4[];
extern S32 g_9bdeec[];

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
    unsigned char win[4];
    unsigned char cnt[4];
    int i, j, r;

    if (g_settings.opt3 == 0) {
        if (g_92f35a == 0) {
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
            if (neg[0] == g_9bdb55[0] && neg[1] == g_9bdd9d) return 2;
            if (neg[0] == g_9bdb55[0]) return 1;
            if (neg[1] == g_9bdd9d) return 0;
            if (g_9bdb55[0] < g_9bdd9d) {
                if (pos[0] > 0) return 0;
            }
            if (g_9bdd9d < g_9bdb55[0]) {
                if (pos[1] > 0) return 1;
            }
            if (pos[1] < pos[0]) return 0;
            if (pos[0] < pos[1]) return 1;
            return 2;
        } else {
            short x = *(short *)((char *)g_9bdca4 + (g_9bdb78[0] << 5));
            short y = *(short *)((char *)g_9bdeec + (g_9bddc0 << 5));
            if (y < x) return 0;
            if (x < y) return 1;
            return 2;
        }
    }
    if (g_92f35a != 0) {
        short x = *(short *)((char *)g_9bdca4 + (g_9bdb78[0] << 5));
        int y = *(short *)((char *)g_9bdeec + (g_9bddc0 << 5));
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
            if (j < g_sides[i].b05) {
                unsigned char o = (&g_sides[i].b28)[j];
                int *m = g_sides[i].memberPtr[o];
                if (m) {
                    unsigned char f = *((unsigned char *)m[4] + 0x4f0) & 0x80;
                    flags[i][j] = f;
                    if (f && o == g_sides[i].b01) win[i] = f;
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
