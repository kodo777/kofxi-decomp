/* NON-MATCHING best attempt: best 89.4% kept (this round 87.9% but SIZE NOW MATCHES 3024): loops written for(i=0,x=X0;i<N;i++){draw((float)x,..,g_3660c0[buf[i]-28],..); x+=14;} (buf[i] not explicit p: CW strength-reduces p itself) remove the extra hoisted lb + load-delay nop (3048->3024 bytes) and x+=14 in body fixes the i/x/p increment order; copy in build/scratch/fun_00192da0.buf_i_3024.c. Left: in-loop base la g_3660c0 must be created before the lb (colorsolve: n111 la before n107 lb; target base coalesces into a0, addu a0,a0,a2); (char*)g_3660c0+(c-28)*8 made no change; 552 loop (9e9720!=0 branch) wants i=s2,x=s4,p=s3 vs ours i=s3,x=s2,p=s4 - maybe per-block i/x declarations. Not tried: local char(*)[8] base pointer, optsweep pragmas. */
#include "symbols.h"
#include "scene.h"
#include "settings.h"

extern char s_364290[];
extern int challenge_isFlag8000Set(void);
extern void FUN_0020a3e0(void);
extern int hud_isVersusMode(void);

#define STR(C) ((char *)g_3660c0 + ((C) - 28) * 8)
#define DRAW(X, Y, S) gfx_drawString(X, Y, 15.5f, 512.0f, S, g_9bd538, 0, 1, -1, 0)
#define LOOP(X0, N, Y) \
    for (i = 0, x = (X0); i < (N); i++) { \
        gfx_drawString((float)x, Y, 15.5f, 512.0f, STR(buf[i]), g_9bd538, 0, 1, -1, 0); \
        x += 14; \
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
                                for (i = 0, x = 120; i < 2; i++, x += 14) {
                                    gfx_drawString((float)x, y, w, h, STR(buf[i]), g_9bd538, 0, 1, m, 0);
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
                                for (i = 0, x = 552; i < 2; i++, x += 14) {
                                    gfx_drawString((float)x, y, w, h, STR(buf[i]), g_9bd538, 0, 1, m, 0);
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
