/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bc8a0 g_9bc8a0_shared_h
#define g_3660c0 g_3660c0_shared_h
#define g_364c70 g_364c70_shared_h
#include "symbols.h"
#include "scene.h"
#include "task.h"
#include "settings.h"
#undef g_9bc8a0
#undef g_3660c0
#undef g_364c70

typedef struct {
    float x, y, z;
} Pos192da0;
extern Pos192da0 g_9bc8a0[3];
extern char s_3de8c8[], s_3de8d0[], s_3de8d8[];   /* "%02d", "%03d", "%08d" */
typedef struct {
    short u, v, w, h;
} Rect192da0;
extern Rect192da0 g_3660c0[];
extern Rect192da0 g_364c70[];
extern char s_364290[];

/* FUN_00192da0 0x192DA0, 3024 bytes */
/* desc: HUD task of one side: the win count / streak (challenge, versus or endless) and the score with its digits at the side's
 * corner, depending on the mode and the play style. */
void FUN_00192da0(Task *t)
{
    char buf[32];
    Side *p;
    int i;
    int side;
    int *w;
    int n;

    n = challenge_isFlag8000Set();
    if (n) {
        return;
    }
    w = t->work;
    side = *w;
    p = &g_sides[side];
    if (g_1d4d918 & 4) {
        if (g_gameMode == 13) {
            FUN_0020a3e0();
        } else {
            if (g_gameMode == 8) {
                return;
            }
            if (g_gameMode == 7 && side == g_9e9720) {
                if (g_9e9720 == 0) {
                    if (g_settings.playStyle == 3) {
                        if (p->h14) {
                            gfx_drawString((char *)&g_3660c0[12], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8c8, p->h14);
                            for (i = 0; i < 2; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString((char *)&g_3660c0[11], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        gfx_drawString((char *)&g_3660c0[11], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                } else {
                    if (g_settings.playStyle == 3) {
                        if (p->h14) {
                            gfx_drawString((char *)&g_3660c0[12], g_9bd538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8c8, p->h14);
                            for (i = 0; i < 2; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString((char *)&g_3660c0[11], g_9bd538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        gfx_drawString((char *)&g_3660c0[11], g_9bd538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                }
            } else if (p->b0a == 1) {
                if ((g_9bdb10 & 3) == 3) {
                    if (g_gameMode != 13) {
                        switch (side) {
                        case 0:
                            if (p->h14) {
                                if (hud_isVersusMode()) {
                                    n = -1;
                                    gfx_drawString((char *)&g_3660c0[13], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    gfx_drawString((char *)&g_3660c0[12], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, p->h14);
                                for (i = 0; i < 2; i++) {
                                    gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                gfx_drawString((char *)&g_3660c0[11], g_9bd538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        case 1:
                            if (p->h14) {
                                if (hud_isVersusMode()) {
                                    n = -1;
                                    gfx_drawString((char *)&g_3660c0[13], g_9bd538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    gfx_drawString((char *)&g_3660c0[12], g_9bd538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                FUN_001297c8(buf, s_3de8c8, p->h14);
                                for (i = 0; i < 2; i++) {
                                    gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                gfx_drawString((char *)&g_3660c0[11], g_9bd538, 488.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        }
                    }
                } else {
                    switch (side) {
                    case 0:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            gfx_drawString((char *)&g_3660c0[12], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            for (i = 0; i < 3; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString((char *)&g_3660c0[14], g_9bd538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d8, p->i44);
                            for (i = 0; i < 8; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 112, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    case 1:
                        if (g_gameMode == 6 || g_gameMode == 14) {
                            gfx_drawString((char *)&g_3660c0[12], g_9bd538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d0, g_9bda10);
                            for (i = 0; i < 3; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            gfx_drawString((char *)&g_3660c0[14], g_9bd538, 420.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            FUN_001297c8(buf, s_3de8d8, p->i44);
                            for (i = 0; i < 8; i++) {
                                gfx_drawString((char *)&g_3660c0[buf[i] - 28], g_9bd538, i * 14 + 472, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (g_settings.playStyle == 1 && g_9bc8a0[0].z > 1.0f) {
        if (side) {
            gfx_drawString((char *)&g_364c70[p->b2c], s_364290, 552.0f, 51.0f + g_9bc8a0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        } else {
            gfx_drawString((char *)&g_364c70[p->b2c], s_364290, 62.0f, 51.0f + g_9bc8a0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        }
    }
}
