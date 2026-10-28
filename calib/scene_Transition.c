/* scene 8: transition scene (Ghidra FUN_00329670) */
typedef void (*SceneFn)(int);

extern unsigned short g_prevSceneId;
extern unsigned char  g_92f360;
extern unsigned char  g_9ba220;
extern int            g_9ba228;

extern void FUN_001717d0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_001a0c00(void);
extern void FUN_0031e7f0(int, int, int);
extern void setSceneId(int);
extern void scene_setNext(SceneFn);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void scene_change(SceneFn, int);
extern void FUN_00163b80(int);
extern void FUN_001346c0(int);
extern void FUN_00329760(int);
extern void FUN_003297d0(int);

void FUN_00329670(int p)
{
    FUN_001717d0();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_001a0c00();
    FUN_0031e7f0(0, 0, 0);
    setSceneId(8);
    if (g_prevSceneId == 0) {
        scene_setNext(FUN_00163b80);
    } else {
        scene_setNext(FUN_001346c0);
    }
    FUN_001762f0();
    FUN_001768a0(p, 14);
    FUN_00178450();
    if (g_92f360 == 1) {
        scene_change(FUN_00329760, p);
    } else {
        scene_change(FUN_003297d0, p);
    }
    g_9ba220 = 0;
    g_9ba228 = 0;
}
