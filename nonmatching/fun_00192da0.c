/* NON-MATCHING best attempt: best 82.8%: structure matches (nested dup-else for A/B, switch(s1) case0 then case1, loop vars s2/s3/s4 ok). Remaining: target hoists 11.0/15.5/512.0/-1 into f20-f22/s3 in the C1 (g_9bdb10&3==3, h14!=0) paths and uses s5 (frame 0xa0 vs ours 0x90), loop index temp scheduling (addiu a1,v0,-28 / sll a2,a1,3 order) differs; tried g_settings.playStyle, int c temp, LOOP macro */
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
                                if (FUN_00192d60()) {
                                    DRAW(64.0f, 11.0f, s_366128);
                                } else {
                                    DRAW(64.0f, 11.0f, s_366120);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                LOOP(120, 2, 11.0f);
                            } else {
                                DRAW(64.0f, 11.0f, s_366118);
                            }
                            break;
                        case 1:
                            if (s0->h14 != 0) {
                                if (FUN_00192d60()) {
                                    DRAW(496.0f, 11.0f, s_366128);
                                } else {
                                    DRAW(496.0f, 11.0f, s_366120);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                LOOP(552, 2, 11.0f);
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
