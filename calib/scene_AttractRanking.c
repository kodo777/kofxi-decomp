/* attract ranking scene init (Ghidra FUN_00130000) */
typedef void (*SceneFn)(int);

extern unsigned short g_prevSceneId;
extern unsigned char  g_4155c0;
extern unsigned char  g_4155c8;
extern char s_3dc460[];
extern char s_3dc470[];

extern void setSceneId(int);
extern void FUN_001a0d40(void);
extern void FUN_001a0c00(void);
extern void FUN_001558c0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void task_create(SceneFn, char *, int, int, int);
extern void scene_setLabel(char *);
extern void FUN_0031e7f0(int, int, int);
extern void scene_setNext(SceneFn);
extern void scene_change(SceneFn, int);
extern void FUN_00130180(int);
extern void FUN_00329670(int);
extern void FUN_00163b80(int);
extern void FUN_001300e0(int);

void FUN_00130000(int p)
{
    setSceneId(0x103);
    FUN_001a0d40();
    FUN_001a0c00();
    FUN_001558c0();
    FUN_00155a10();
    FUN_0014d1f0();
    g_4155c0 = 0;
    g_4155c8 = 0;
    task_create(FUN_00130180, s_3dc460, 9, 4, 0);
    scene_setLabel(s_3dc470);
    FUN_0031e7f0(0, 0, 0);
    if (g_prevSceneId == 5) {
        scene_setNext(FUN_00329670);
    } else {
        scene_setNext(FUN_00163b80);
    }
    scene_change(FUN_001300e0, p);
}
