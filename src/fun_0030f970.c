/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_GamePlayFightLoop scene_GamePlayFightLoop_shared_h
#include "symbols.h"
#undef scene_GamePlayFightLoop

void scene_GamePlayFightStartLoop(Task *t);
extern unsigned char g_9b4820;
void scene_GamePlayFightLoop(Task *t);
void side_applyPendingTaskStates(Task *t);

extern char s_4036b8[];
extern char s_4036c0[];
extern char s_4036c8[];
extern char s_4036d0[];
extern char s_4036d8[];
extern char s_4036e8[];
extern char s_4036f8[];
extern char s_403708[];
extern char s_403710[];

/* scene_GamePlayFightStartLoop 0x30F970, 1456 bytes */
/* desc: Gameplay state that waits for the fight start flag, then clears the HUD state, creates the HUD tasks and switches to the
 * fight loop. */
void scene_GamePlayFightStartLoop(Task *t)
{
    Task *tk;
    int u36;
    HudCtrlWork *rw;
    HudPanelWork *w;
    HudCtrlWork *hw;
    HudStockWork *gw;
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
            g_bc11_0[i].alpha = 0;
            g_bc11_0[i].blinkTimer = 0;
            g_bc11_0[i].flashing = 0;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 4; k++) {
                    g_bc1_0[i].member[j].v[k].x = 0.0f;
                    g_bc1_0[i].member[j].v[k].y = 0.0f;
                    g_bc1_0[i].member[j].v[k].z = 0.0f;
                }
                g_bc1_0[i].member[j].alpha = 0;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    g_bc7_0[i].gauge[j].v[k].x = 0.0f;
                    g_bc7_0[i].gauge[j].v[k].y = 0.0f;
                    g_bc7_0[i].gauge[j].v[k].z = 0.0f;
                }
                g_bc7_0[i].gauge[j].alpha = 0;
            }
        }
        tk = task_create(hud_timerTask, s_4036b8, 66, 188, 0);
        w = tk->work;
        w->side = 0;
        w->offX = 256;
        w->offY = -128;
        w->z = 14.0f;
        w->i0c = -1;
        w->state = 0;
        w->blink = 0;
        tk = task_create(hud_hpBarCtrlTask, s_4036c0, 57, 188, 0);
        w = tk->work;
        w->side = 0;
        w->offX = -296;
        w->offY = 16;
        w->z = 14.95f;
        w->i0c = -1;
        w->state = 0;
        tk = task_create(hud_sideGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_create(hud_hpBarCtrlTask, s_4036c0, 57, 188, 0);
        w = tk->work;
        w->side = 1;
        w->offX = 640;
        w->offY = 16;
        w->z = 14.95f;
        w->i0c = -1;
        w->state = 0;
        tk = task_create(hud_sideGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_create(hud_stockCtrlTask, s_4036c8, 57, 20, 0);
        gw = tk->work;
        gw->ctrl5 = 255;
        gw->ctrl6 = 255;
        gw->ctrl7 = 255;
        gw->ctrl8 = 255;
        gw->powerStocks = 0;
        gw->side = 0;
        gw->skillStocks = 0;
        gw->state = 0;
        gw->powerState = 1;
        gw->skillState = 0;
        tk = task_create(hud_stockCtrlTask, s_4036c8, 57, 20, 0);
        gw = tk->work;
        gw->ctrl5 = 255;
        gw->ctrl6 = 255;
        gw->ctrl7 = 255;
        gw->ctrl8 = 255;
        gw->powerStocks = 0;
        gw->side = 1;
        gw->skillStocks = 0;
        gw->state = 0;
        gw->powerState = 1;
        gw->skillState = 0;
        tk = task_create(hud_powerSkillGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = task_create(hud_powerSkillGaugeBarsTask, s_4036c8, 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = task_create(scene_GamePlayStartCtrlTask, s_4036d0, 57, 3, 0);
        rw = tk->work;
        rw->side = 0;
        rw->state = 0;
        slots_releaseFirstSix();
        tk = task_create(hud_hitComboTask, s_4036d8, 57, 3, 0);
        hw = tk->work;
        hw->side = 0;
        hw->state = 64;
        tk = task_create(hud_hitComboTask, s_4036d8, 57, 3, 0);
        hw = tk->work;
        hw->side = 1;
        hw->state = 64;
        tk = task_create(hud_sideMessageTask, s_4036e8, 57, 3, 0);
        rw = tk->work;
        rw->side = 0;
        rw->state = 0;
        tk = task_create(hud_sideMessageTask, s_4036f8, 57, 3, 0);
        rw = tk->work;
        rw->side = 1;
        rw->state = 0;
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
