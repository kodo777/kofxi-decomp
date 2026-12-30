/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bc8a0 g_9bc8a0_shared_h
#define g_1d4d918 g_1d4d918_shared_h
#define g_9bc8dc g_9bc8dc_shared_h
#define gfx_resetDepthCounters gfx_resetDepthCounters_shared_h
#define hud_sideGaugeBarsTask hud_sideGaugeBarsTask_shared_h
#define FUN_00190d20 FUN_00190d20_shared_h
#define scene_GamePlayStartCtrlTask scene_GamePlayStartCtrlTask_shared_h
#define hud_sideMessageTask hud_sideMessageTask_shared_h
#define scene_GamePlayFightLoop scene_GamePlayFightLoop_shared_h
#define scene_GamePlayStartBgm scene_GamePlayStartBgm_shared_h
#define slots_releaseFirstSix slots_releaseFirstSix_shared_h
#include "symbols.h"
#undef g_9bc8a0
#undef g_1d4d918
#undef g_9bc8dc
#undef gfx_resetDepthCounters
#undef hud_sideGaugeBarsTask
#undef FUN_00190d20
#undef scene_GamePlayStartCtrlTask
#undef hud_sideMessageTask
#undef scene_GamePlayFightLoop
#undef scene_GamePlayStartBgm
#undef slots_releaseFirstSix

void FUN_0030f970(Task *t);
typedef struct {
    float x;
    float y;
    float z;
} Vec30f970;
typedef struct {
    Vec30f970 v[4];
    float f30[3];
    short h30;
} Quad30f970;
typedef struct {
    Vec30f970 v[4];
    short h30;
    short h32;
    char b34;
} Quadx30f970;
typedef struct {
    char unk0[8];
    int i08;
    int i0c;
    char unk16[4];
    short h14;
    short h16;
    float f18;
    char unk28[156];
    char bb8;
    char unk185;
    char bba;
} Bar30f970;
typedef struct {
    char b00;
    unsigned char b01;
    char b02;
    char b03;
    char unk4;
    unsigned char b05;
    unsigned char b06;
    unsigned char b07;
    unsigned char b08;
    char unk9[3];
    int i0c;
    int i10;
} Stock30f970;
extern int g_1d4d918;
extern Vec30f970 g_9bc8a0[4];
extern short g_9bc8dc;
extern Quadx30f970 g_bc11_0[4];
extern Quad30f970 g_bc1_0[4][3];
extern Quad30f970 g_bc7_0[4][2];
extern unsigned char g_9b4820;
void gfx_resetDepthCounters(void);
void hud_timerTask(Task *t);
void hud_hpBarCtrlTask(Task *t);
void hud_sideGaugeBarsTask(Task *t);
void hud_stockCtrlTask(Task *t);
void FUN_00190d20(Task *t);
void scene_GamePlayStartCtrlTask(Task *t);
void hud_hitComboTask(Task *t);
void hud_sideMessageTask(Task *t);
void hud_sideInfoTask(Task *t);
void scene_GamePlayFightLoop(Task *t);
void side_applyPendingTaskStates(Task *t);
void scene_GamePlayStartBgm(int a);
void slots_releaseFirstSix(void);

extern char s_4036b8[];
extern char s_4036c0[];
extern char s_4036c8[];
extern char s_4036d0[];
extern char s_4036d8[];
extern char s_4036e8[];
extern char s_4036f8[];
extern char s_403708[];
extern char s_403710[];

/* FUN_0030f970 0x30F970, 1456 bytes */
/* desc: Fight start: on the first frame clears the HUD state and creates the HUD tasks (TIMER, HPBAR, POWBAR, READY, HitCombo,
 * 1P/2P TELOP, 1P/2P INFO), then changes the scene to the fight loop. */
void FUN_0030f970(Task *t)
{
    Task *tk;
    int u36;
    char *rw;
    Bar30f970 *w;
    char *hw;
    Stock30f970 *gw;
    int *pw;
    int *iw;
    int i;
    int j;
    int k;

    gfx_resetDepthCounters();
    if (g_1d4d918 & 2) {
        for (i = 0; i < 4; i++) {
            g_9bc8a0[i].x = 0.0f;
            g_9bc8a0[i].y = 0.0f;
            g_9bc8a0[i].z = 0.0f;
        }
        g_9bc8dc = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                g_bc11_0[i].v[j].x = 0.0f;
                g_bc11_0[i].v[j].y = 0.0f;
                g_bc11_0[i].v[j].z = 0.0f;
            }
            g_bc11_0[i].h30 = 0;
            g_bc11_0[i].h32 = 0;
            g_bc11_0[i].b34 = 0;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 4; k++) {
                    g_bc1_0[i][j].v[k].x = 0.0f;
                    g_bc1_0[i][j].v[k].y = 0.0f;
                    g_bc1_0[i][j].v[k].z = 0.0f;
                }
                g_bc1_0[i][j].h30 = 0;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    g_bc7_0[i][j].v[k].x = 0.0f;
                    g_bc7_0[i][j].v[k].y = 0.0f;
                    g_bc7_0[i][j].v[k].z = 0.0f;
                }
                g_bc7_0[i][j].h30 = 0;
            }
        }
        tk = task_create(hud_timerTask, s_4036b8, 66, 188, 0);
        w = tk->work;
        w->i08 = 0;
        w->h14 = 256;
        w->h16 = -128;
        w->f18 = 14.0f;
        w->i0c = -1;
        w->bb8 = 0;
        w->bba = 0;
        tk = task_create(hud_hpBarCtrlTask, s_4036c0, 57, 188, 0);
        w = tk->work;
        w->i08 = 0;
        w->h14 = -296;
        w->h16 = 16;
        w->f18 = 14.95f;
        w->i0c = -1;
        w->bb8 = 0;
        tk = task_create(hud_sideGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_create(hud_hpBarCtrlTask, s_4036c0, 57, 188, 0);
        w = tk->work;
        w->i08 = 1;
        w->h14 = 640;
        w->h16 = 16;
        w->f18 = 14.95f;
        w->i0c = -1;
        w->bb8 = 0;
        tk = task_create(hud_sideGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_create(hud_stockCtrlTask, s_4036c8, 57, 20, 0);
        gw = tk->work;
        gw->b05 = 255;
        gw->b06 = 255;
        gw->b07 = 255;
        gw->b08 = 255;
        gw->i0c = 0;
        gw->b00 = 0;
        gw->i10 = 0;
        gw->b01 = 0;
        gw->b02 = 1;
        gw->b03 = 0;
        tk = task_create(hud_stockCtrlTask, s_4036c8, 57, 20, 0);
        gw = tk->work;
        gw->b05 = 255;
        gw->b06 = 255;
        gw->b07 = 255;
        gw->b08 = 255;
        gw->i0c = 0;
        gw->b00 = 1;
        gw->i10 = 0;
        gw->b01 = 0;
        gw->b02 = 1;
        gw->b03 = 0;
        tk = task_create(FUN_00190d20, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_create(FUN_00190d20, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_create(scene_GamePlayStartCtrlTask, s_4036d0, 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        slots_releaseFirstSix();
        tk = task_create(hud_hitComboTask, s_4036d8, 57, 3, 0);
        hw = tk->work;
        hw[0] = 0;
        hw[1] = 64;
        tk = task_create(hud_hitComboTask, s_4036d8, 57, 3, 0);
        hw = tk->work;
        hw[0] = 1;
        hw[1] = 64;
        tk = task_create(hud_sideMessageTask, s_4036e8, 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        tk = task_create(hud_sideMessageTask, s_4036f8, 57, 3, 0);
        rw = tk->work;
        rw[0] = 1;
        rw[1] = 0;
        tk = task_create(hud_sideInfoTask, s_403708, 66, 4, 0);
        iw = tk->work;
        *iw = 0;
        tk = task_create(hud_sideInfoTask, s_403710, 66, 4, 0);
        iw = tk->work;
        *iw = 1;
        scene_change((SceneFn)scene_GamePlayFightLoop, (int)t);
    }
    side_applyPendingTaskStates(t);
    if (g_9b4820 & 1) {
        if (!(g_1d4d918 & 1)) {
            scene_GamePlayStartBgm(1);
        }
        g_1d4d918 |= 1;
        g_9b4820 |= 2;
    }
}
