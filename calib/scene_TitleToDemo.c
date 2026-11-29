/* scene 8: transition scene (Ghidra scene_TitleToDemo) */
typedef void (*SceneFn)(int);

extern unsigned short g_prevSceneId;
extern unsigned char  g_92f360;
extern unsigned char  g_9ba220;
extern int            g_9ba228;

extern void fx_initAll8(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void setSceneId(int);
extern void scene_setNext(SceneFn);
extern void result_resetState(void);
extern void result_createTask(int, int);
extern void result_clearFlag(void);
extern void scene_change(SceneFn, int);
extern void scene_ReturnToTitle(int);
extern void scene_AttractLeaderSel(int);
extern void scene_TitleToDemoLoop(int);
extern void scene_TitleToDemoExit(int);

void scene_TitleToDemo(int p)
{
    fx_initAll8();
    task_initPool();
    slots_releaseAll();
    side_resetByMode();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(8);
    if (g_prevSceneId == 0) {
        scene_setNext(scene_ReturnToTitle);
    } else {
        scene_setNext(scene_AttractLeaderSel);
    }
    result_resetState();
    result_createTask(p, 14);
    result_clearFlag();
    if (g_92f360 == 1) {
        scene_change(scene_TitleToDemoLoop, p);
    } else {
        scene_change(scene_TitleToDemoExit, p);
    }
    g_9ba220 = 0;
    g_9ba228 = 0;
}
