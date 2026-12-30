#include "symbols.h"
extern void scene_CharaSelectDirectorTask(void);

extern unsigned char g_4158c0;
extern int           g_415950;
extern int           g_415958;
extern short         g_415960;
extern char s_3dc4e0[];

extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void side_setReady(void);
extern void gfx_setFadeColors(int, int, int);
extern void menu_resetSelectTimers(void);

void scene_CharaSelect(int p)
{
    pool_resetSlots9eb900();
    file_resetSceneResources();
    side_flushPending();
    side_setReady();
    sys_resetForScene();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x301);
    scene_setNext(scene_LeaderSelect);
    g_415958 = 0;
    g_415950 = 0;
    task_create(scene_CharaSelectDirectorTask, s_3dc4e0, 9, 4, 0);
    scene_change(scene_CharaSelectLoop, p);
    g_4158c0 = 0;
    menu_resetSelectTimers();
    g_415960 = 0;
}
