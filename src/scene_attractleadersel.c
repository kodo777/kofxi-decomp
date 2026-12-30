#include "symbols.h"
extern void FUN_00134970(void);
extern void scene_LeaderSelectDirectorTask(void);
extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void slots32_release(void);
extern void menu_buildCharaUnlockMask(int);
extern void side_setReady(void);
extern void menu_resetSelectTimers(void);

void scene_AttractLeaderSel(int p)
{
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    slots32_release();
    g_4158c0 = 0;
    g_4158b8 = 0;
    side_flushPending();
    g_9bda98 = 0;
    g_9bdaa0 = 2;
    g_92f338 = 0;
    g_9bda08 = 0;
    g_9bd9f8 = 0;
    g_9bda10 = 0;
    stage_buildRandomOrder();
    menu_buildRandomTeams(0);
    menu_buildCharaUnlockMask(0);
    g_gameMode = GM_ARCADE;
    g_settings.playStyle = 0;
    g_settings.arcadeMode = g_gameOpts.arcadeMode;
    g_settings.opt3 = g_gameOpts.o3;
    task_create(scene_LeaderSelectDirectorTask, "LeaderDirector", 9, 4, 0);
    setSceneId(0x104);
    scene_setNext(scene_AttractDemoFight);
    side_setReady();
    menu_saveLeaderDoneFlags();
    scene_setLabel("LEADER SEL DEBUG");
    scene_change(scene_LeaderSelectLoop, p);
}
/* menu_shouldSkipLeaderSelect 0x1347F0, 96 bytes */
/* desc: predicate that makes scene_LeaderSelect go straight to gameplay */
int menu_shouldSkipLeaderSelect(void)
{
    if (g_sceneId == 0x102) {
        return 0;
    }
    if (g_gameMode == GM_NETWORK_14) {
        return 0;
    }
    if (g_gameMode == GM_NETWORK_13) {
        return 0;
    }
    return g_9cb286 == 2;
}
/* scene_LeaderSelect 0x134850, 224 bytes */
void scene_LeaderSelect(int p)
{
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    slots32_release();
    g_4158c0 = 0;
    g_4158b8 = 0;
    if (menu_shouldSkipLeaderSelect()) {
        FUN_00134970();
        scene_change(scene_GamePlay, p);
        return;
    }
    task_create(scene_LeaderSelectDirectorTask, "LeaderDirector", 9, 4, 0);
    setSceneId(0x302);
    menu_resetSelectTimers();
    menu_saveLeaderDoneFlags();
    scene_setLabel("LEADER SELECT");
    scene_setNext(scene_GamePlay);
    scene_change(scene_LeaderSelectLoop, p);
}
