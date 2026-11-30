/* NON-MATCHING best attempt: best 89.4%: KEY FIX (82.8->89.3): in C1 h14!=0 blocks assign the -1 and floats separately inside BOTH branches of if(hud_isVersusMode()) ({float h,w,y; int m; if(..){h=512;m=-1;w=15.5;y=11;draw(s_366128)} else {same;draw(s_366120)}}) - two defs at the merge stop CW const-propagating m, so it stays in a saved reg (frame 0xa0, s5 saved, f20-f22 now match). short m adds dsll32/dsra32: use int. Still left: C1 loop regs reversed (target i=s2,m=s3,p=s4,x=s5; ours i=s4,x=s3,p=s2,m=s5: try declaring m/i/x/p in the block in other orders); other loops' g_3660c0 base-first scheduling (lui a0 %hi(g_3660c0) before lui 0x4150/addiu a1,v0,-28) and a load-delay nop in the 552 loop (ours 3048 vs 3024 bytes). optsweep pragma not tried this round. */
#include "symbols.h"
#include "scene.h"
#include "settings.h"

extern char s_364290[];
extern int challenge_isFlag8000Set(void);
extern void FUN_0020a3e0(void);
extern int hud_isVersusMode(void);

#define DRAW(X, Y, S) gfx_drawString(X, Y, 15.5f, 512.0f, S, g_9bd538, 0, 1, -1, 0)
#define LOOP(X0, N, Y) \
    for (i = 0, x = (X0), p = buf; i < (N); i++, x += 14, p++) { \
        c = *p - 28; \
        gfx_drawString((float)x, Y, 15.5f, 512.0f, g_3660c0[c], g_9bd538, 0, 1, -1, 0); \
    }

/* FUN_00192da0 0x192DA0, 3024 bytes */
void FUN_00192da0(char *a)
{
    char buf[32];
    int i, x, c;
    char *p;
    int s1;
    Side *s0;

    if (challenge_isFlag8000Set() != 0) {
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
                                float h, w, y;
                                int m;
                                if (hud_isVersusMode()) {
                                    h = 512.0f; m = -1; w = 15.5f; y = 11.0f;
                                    gfx_drawString(64.0f, y, w, h, s_366128, g_9bd538, 0, 1, m, 0);
                                } else {
                                    h = 512.0f; m = -1; w = 15.5f; y = 11.0f;
                                    gfx_drawString(64.0f, y, w, h, s_366120, g_9bd538, 0, 1, m, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                for (i = 0, x = 120, p = buf; i < 2; i++, x += 14, p++) {
                                    gfx_drawString((float)x, y, w, h, g_3660c0[*p - 28], g_9bd538, 0, 1, m, 0);
                                }
                            } else {
                                DRAW(64.0f, 11.0f, s_366118);
                            }
                            break;
                        case 1:
                            if (s0->h14 != 0) {
                                float h, w, y;
                                int m;
                                if (hud_isVersusMode()) {
                                    h = 512.0f; m = -1; w = 15.5f; y = 11.0f;
                                    gfx_drawString(496.0f, y, w, h, s_366128, g_9bd538, 0, 1, m, 0);
                                } else {
                                    h = 512.0f; m = -1; w = 15.5f; y = 11.0f;
                                    gfx_drawString(496.0f, y, w, h, s_366120, g_9bd538, 0, 1, m, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, s0->h14);
                                for (i = 0, x = 552, p = buf; i < 2; i++, x += 14, p++) {
                                    gfx_drawString((float)x, y, w, h, g_3660c0[*p - 28], g_9bd538, 0, 1, m, 0);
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
            gfx_drawString(552.0f, 51.0f + g_9bc8d4, 15.5f, 512.0f, g_364c70[s0->b2c], s_364290, 0, 1, -1, 0);
        } else {
            gfx_drawString(62.0f, 51.0f + g_9bc8d4, 15.5f, 512.0f, g_364c70[s0->b2c], s_364290, 0, 1, -1, 0);
        }
    }
}
