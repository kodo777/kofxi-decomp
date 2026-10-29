#include "symbols.h"

extern unsigned char g_4158c0;
extern unsigned char g_4158b8;
extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern unsigned char g_92f35a;
extern unsigned char g_92f35b;
extern unsigned char g_92f35c;
extern unsigned char g_9cb270;
extern unsigned char g_9cb273;
extern char s_3dc5a8[];
extern char s_3dc5c0[];

extern void FUN_001a0d40(void);
extern void FUN_001558c0(void);
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_00197f80(void);
extern void FUN_001507e0(void);
extern void FUN_00130980(int);
extern void FUN_00130840(int);
extern void FUN_001a0cc0(void);
extern void FUN_00134660(void);
extern void FUN_001354a0(void);
extern void FUN_00134930(int);
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void scene_setLabel(char *);
extern void scene_AttractDemoFight(int);

void scene_AttractLeaderSel(int p)
{
    FUN_001a0d40();
    FUN_001558c0();
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_00197f80();
    g_4158c0 = 0;
    g_4158b8 = 0;
    FUN_001a0d40();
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
    g_92f35a = 0;
    g_92f35b = g_9cb270;
    g_92f35c = g_9cb273;
    task_create(FUN_001354a0, s_3dc5a8, 9, 4, 0);
    setSceneId(0x104);
    scene_setNext(scene_AttractDemoFight);
    FUN_001a0cc0();
    FUN_00134660();
    scene_setLabel(s_3dc5c0);
    scene_change(FUN_00134930, p);
}
