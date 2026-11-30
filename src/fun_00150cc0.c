#include "symbols.h"
extern void FUN_00152e00(void);
extern void FUN_00153930(void);
#include "camera.h"
#include "stage.h"

extern char s_3dd0b0[], s_3dd0b8[], s_3dd0c0[], s_3dd0d0[];
extern void stage_WeatherParticleInit(int);

/* stage_createTasks 0x150CC0, 432 bytes */
/* desc: stage setup: camera home, fade colors, background tasks including "Snow" and "LensFlare" */
void stage_createTasks(void)
{
    Task *t;
    g_92f348 = 0;
    if (g_stageId < 9) {
        g_9bda20 = 0;
        FUN_00152b10();
        stage_loadShadowParams();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        stage_applyFadeColors();
        FUN_00152e00();
        t = task_create(stage_updateEffects, s_3dd0b0, 39, 4, 0);
        stage_createPanelTasks(t);
        stage_createObjectTasks(t);
        if (g_stageId == 3) {
            t = task_create(stage_WeatherParticleTask, s_3dd0b8, 39, 2008, 0);
            if (t) stage_WeatherParticleInit((int)t->work);
        }
        if (g_stageId == 4) {
            task_create(FUN_00153930, s_3dd0c0, 39, 0, 0);
        }
    } else {
        g_9bda20 = 1;
        FUN_00152b10();
        stage_loadShadowParams();
        g_cam.homeX = g_stage.rangeX - 320;
        g_cam.homeY = g_stage.rangeY - 240;
        task_create(stage_updateEffects, s_3dd0b0, 39, 4, 0);
        task_create(stage_ModelDrawTask, s_3dd0d0, 39, 0, 0);
    }
}
