/* NON-MATCHING best attempt: best 82.8%: block-local floats in C1 h14!=0 blocks (float y=11,w=15.5,h=512 before if(FUN_00192d60())) DO reproduce target's f20-f22 hoist and per-branch rematerialization; still left: the -1 arg target keeps in s3 (=> s5 for loop, frame 0xa0) but CW const-propagates our m=-1 (tried block int, function-level int, short m); other loops' g_3660c0 base-first scheduling (lui a0 %hi before addiu a1,v0,-28/sll a2) differs. Next: find what keeps -1 in a reg (non-const source? ptr/struct arg?) */
#include "symbols.h"
#include "scene.h"
#include "settings.h"

extern char s_364290[];
extern int FUN_003542b0(void);
extern void FUN_0020a3e0(void);
extern int FUN_00192d60(void);

#define DRAW(X, Y, S) FUN_001788c0(X, Y, 15.5f, 512.0f, S, g_9bd538, 0, 1, -1, 0)
#define LOOP(X0, N, Y) \
    for (i = 0, x = (X0), p = buf; i < (N); i++, x += 14, p++) { \
        c = *p - 28; \
        FUN_001788c0((float)x, Y, 15.5f, 512.0f, g_3660c0[c], g_9bd538, 0, 1, -1, 0); \
    }

/* FUN_00192da0 0x192DA0, 3024 bytes */
void FUN_00192da0(char *a)
{
    char buf[32];
    int i, x, c;
    char *p;
    int s1;
    short m;
    Side *s0;

    if (FUN_003542b0() != 0) {
        return;
    }
    s1 = **(int **)(a + 16);
    s0 = &g_sides[s1];
    if (g_1d4d918 & 4) {
        if (g_gameMode == 13) {
            FUN_0020a3e0();
        } else if (g_gameMode == 8) {
            return;
        } else {
            if (g_gameMode == 7 && s1 == g_9e9720) {
                if (g_9e9720 == 0) {
                    if (g_settings.playStyle == 3) {
                        if (s0->h14 != 0) {
                            DRAW(64.0f, 13.0f, s_366120);
                            FUN_001297c8(buf, s_3de8c8, s0->h14);
                            LOOP(120, 2, 13.0f);
                        } else {
                            DRAW(64.0f, 13.0f, s_366118);
                        }
                    } else {
                        DRAW(64.0f, 13.0f, s_366118);
                    }
                } else {
                    if (g_settings.playStyle == 3) {
                        if (s0->h14 != 0) {
                            DRAW(496.0f, 13.0f, s_366120);
                            FUN_001297c8(buf, s_3de8c8, s0->h14);
                            LOOP(552, 2, 13.0f);
                        } else {
                            DRAW(488.0f, 13.0f, s_366118);
                        }
                    } else {
                        DRAW(488.0f, 13.0f, s_366118);
                    }
                }
            } else if (s0->b0a == 1) {
                if ((g_9bdb10 & 3) == 3) {
                    if (g_gameMode != 13) {
                        switch (s1) {
                        case 0:
                            if (s0->h14 != 0) {
                                float y = 11.0f, w = 15.5f, h = 512.0f;
                                m = -1;
                                if (FUN_00192d60()) {
                                    FUN_001788c0(64.0f, y, w, h, s_366128, g_9bd538, 0, 1, m, 0);
                                } else {
                                    FUN_001788c0(64.0f, y, w, h, s_366120, g_9bd538, 0, 1, m, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                for (i = 0, x = 120, p = buf; i < 2; i++, x += 14, p++) {
                                    FUN_001788c0((float)x, y, w, h, g_3660c0[*p - 28], g_9bd538, 0, 1, m, 0);
                                }
                            } else {
                                DRAW(64.0f, 11.0f, s_366118);
                            }
                            break;
                        case 1:
                            if (s0->h14 != 0) {
                                float y = 11.0f, w = 15.5f, h = 512.0f;
                                m = -1;
                                if (FUN_00192d60()) {
                                    FUN_001788c0(496.0f, y, w, h, s_366128, g_9bd538, 0, 1, m, 0);
                                } else {
                                    FUN_001788c0(496.0f, y, w, h, s_366120, g_9bd538, 0, 1, m, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                for (i = 0, x = 552, p = buf; i < 2; i++, x += 14, p++) {
                                    FUN_001788c0((float)x, y, w, h, g_3660c0[*p - 28], g_9bd538, 0, 1, m, 0);
                                }
                            } else {
                                DRAW(488.0f, 11.0f, s_366118);
                            }
                            break;
                        }
                    }
                } else {
                    switch (s1) {
                    case 0:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            DRAW(64.0f, 13.0f, s_366120);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            LOOP(120, 3, 13.0f);
                        } else {
                            DRAW(64.0f, 13.0f, s_366130);
                            FUN_001297c8(buf, s_3de8d8, s0->i44);
                            LOOP(112, 8, 13.0f);
                        }
                        break;
                    case 1:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            DRAW(496.0f, 13.0f, s_366120);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            LOOP(552, 3, 13.0f);
                        } else {
                            DRAW(420.0f, 13.0f, s_366130);
                            FUN_001297c8(buf, s_3de8d8, s0->i44);
                            LOOP(472, 8, 13.0f);
                        }
                        break;
                    }
                }
            }
        }
    }
    if (g_settings.playStyle == 1 && !(g_9bc8a8 <= 1.0f)) {
        if (s1 != 0) {
            FUN_001788c0(552.0f, 51.0f + g_9bc8d4, 15.5f, 512.0f, g_364c70[s0->b2c], s_364290, 0, 1, -1, 0);
        } else {
            FUN_001788c0(62.0f, 51.0f + g_9bc8d4, 15.5f, 512.0f, g_364c70[s0->b2c], s_364290, 0, 1, -1, 0);
        }
    }
}
