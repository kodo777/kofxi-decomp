#include "symbols.h"

extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern char s_3dc5a8[];
extern char s_3dc5d8[];

extern void FUN_001a0d40(void);
extern void sys_resetForScene(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_00197f80(void);
extern int  FUN_001347f0(void);
extern void FUN_00134970(void);
extern void FUN_00130800(void);
extern void FUN_00134660(void);
extern void FUN_001354a0(void);
extern void FUN_00134930(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void scene_setLabel(char *);
extern void scene_GamePlay(int);

/* scene_LeaderSelect 0x134850, 224 bytes */
void scene_LeaderSelect(int p)
{
    FUN_001a0d40();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    FUN_00197f80();
    g_4158c0 = 0;
    g_4158b8 = 0;
    if (FUN_001347f0()) {
        FUN_00134970();
        scene_change(scene_GamePlay, p);
        return;
    }
    task_create(FUN_001354a0, s_3dc5a8, 9, 4, 0);
    setSceneId(0x302);
    FUN_00130800();
    FUN_00134660();
    scene_setLabel(s_3dc5d8);
    scene_setNext(scene_GamePlay);
    scene_change(FUN_00134930, p);
}
