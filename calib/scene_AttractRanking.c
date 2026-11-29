/* attract ranking scene init (Ghidra scene_AttractRanking) */
typedef void (*SceneFn)(int);

extern unsigned short g_prevSceneId;
extern unsigned char  g_4155c0;
extern unsigned char  g_4155c8;
extern char s_3dc460[];
extern char s_3dc470[];

extern void setSceneId(int);
extern void side_flushPending(void);
extern void side_resetByMode(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void task_create(SceneFn, char *, int, int, int);
extern void scene_setLabel(char *);
extern void gfx_setFadeColors(int, int, int);
extern void scene_setNext(SceneFn);
extern void scene_change(SceneFn, int);
extern void scene_AttractRankingLoadTask(int);
extern void scene_TitleToDemo(int);
extern void scene_ReturnToTitle(int);
extern void scene_AttractRankingLoop(int);

void scene_AttractRanking(int p)
{
    setSceneId(0x103);
    side_flushPending();
    side_resetByMode();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    g_4155c0 = 0;
    g_4155c8 = 0;
    task_create(scene_AttractRankingLoadTask, s_3dc460, 9, 4, 0);
    scene_setLabel(s_3dc470);
    gfx_setFadeColors(0, 0, 0);
    if (g_prevSceneId == 5) {
        scene_setNext(scene_TitleToDemo);
    } else {
        scene_setNext(scene_ReturnToTitle);
    }
    scene_change(scene_AttractRankingLoop, p);
}
