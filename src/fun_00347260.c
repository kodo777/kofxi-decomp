#include "symbols.h"
extern int FUN_002110c0(void);
extern void FUN_0021e2a8(int, void *, void *);
extern short g_1dfbe96;
extern int g_1ddead0;
extern int g_3d40a0;
extern char g_1ddfe80[];
extern char g_3d4200[];
extern char g_1de00e0[];
extern char g_1c0a040[];
extern char g_1c0a020[];
extern char g_405200[];

/* net_setAwaitReplyNext 0x347260, 304 bytes */
/* desc: Sets a 1200 timeout and switches to net_awaitReplyLoop with the given next scene function. */
void net_setAwaitReplyNext(void *fn)
{
    g_1dfbe96 = 1200;
    scene_setCurrentAndNext((int)net_awaitReplyLoop, (SceneFn)fn);
}

void FUN_00347280(void)
{
    scene_setCurrentAndNext((int)FUN_00209950, (SceneFn)FUN_003472a0);
}

void FUN_003472a0(void)
{
    g_1ddeab8 = (int)g_1ddfe80;
    g_1ddead0 = (int)g_3d4200;
    g_3d40a0 = (int)g_1de00e0;
    scene_setCurrentAndNext((int)func_00346F30, (SceneFn)func_003472F0);
}

void func_003472F0(void)
{
    int buf[12];
    FUN_001272d8(buf, 0, 48);
    buf[0] = 17;
    buf[1] = 1;
    FUN_00129f70(&buf[2], g_1c0a040);
    FUN_0021e2a8(FUN_002110c0(), &buf[6], g_1c0a020);
    buf[9] = 4;
    FUN_00129f70(&buf[10], g_405200);
    FUN_0020fe58(g_1ddeab8, 0x4010, buf, 48);
    net_setAwaitReplyNext((void *)net_requestServerListFresh);
}
