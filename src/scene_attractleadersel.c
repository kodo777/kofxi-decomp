#pragma readonly_strings on   /* string literals in .rodata, as in the original build (docs/FILE-SPLITS.md) */
#include "symbols.h"
extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern void side_flushPending(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void slots32_release(void);
extern void FUN_001507e0(void);
extern void FUN_00130980(int);
extern void FUN_00130840(int);
extern void side_setReady(void);
extern void FUN_00134660(void);
extern void FUN_001354a0(void);
extern void FUN_00134930(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void scene_setLabel(char *);
extern void scene_AttractDemoFight(int);
extern int  FUN_001347f0(void);
extern void FUN_00134970(void);
extern void FUN_00130800(void);
extern void scene_GamePlay(int);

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
    FUN_001507e0();
    FUN_00130980(0);
    FUN_00130840(0);
    g_gameMode = GM_ARCADE;
    g_settings.playStyle = 0;
    g_settings.opt0 = g_gameOpts.o0;
    g_settings.opt3 = g_gameOpts.o3;
    task_create(FUN_001354a0, "LeaderDirector", 9, 4, 0);
    setSceneId(0x104);
    scene_setNext(scene_AttractDemoFight);
    side_setReady();
    FUN_00134660();
    scene_setLabel("LEADER SEL DEBUG");
    scene_change(FUN_00134930, p);
}
/* FUN_001347f0 0x1347F0, 96 bytes */
int FUN_001347f0(void)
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
    if (FUN_001347f0()) {
        FUN_00134970();
        scene_change(scene_GamePlay, p);
        return;
    }
    task_create(FUN_001354a0, "LeaderDirector", 9, 4, 0);
    setSceneId(0x302);
    FUN_00130800();
    FUN_00134660();
    scene_setLabel("LEADER SELECT");
    scene_setNext(scene_GamePlay);
    scene_change(FUN_00134930, p);
}
