/* NON-MATCHING best attempt: best 85.4%: file_invalidateLoadCache takes void (src/fun_00301fd0.c), so the target's a0=14/a1=lbu at the call are incidental, not args; plain named globals in order g_1ddfe48=0; g_9e9478=0x10000; g_9bdae0|=2; g_1ddfe40=0; g_gameMode=14 put the lbu right after sw g_9e9478 with no pointer trick (85.4%, saved). Left: li a0,14 and lui v1,%hi(g_9bdae0) are scheduled before lui/sw g_1ddfe40 (target: after it; ours uses v0 for hi(g_1ddfe40), target reuses v1), a colouring/post-schedule difference. Worse: |= last (62.9%), split t=g_9bdae0 early + g_9bdae0=t|2 last (62.9%: lbu then sinks after all stores). Next: permuter (few non-register words), or statement/temp variants around g_1ddfe40/g_gameMode */
#include "symbols.h"

extern void net_startScreenExitFade(void (*)(void));
extern void file_invalidateLoadCache(void);
extern void FUN_00301ae0(int, int);
extern void gfx_initUiQuadBuffers(void);
extern void net_startMatchModeSetup(int);
void FUN_00350400(void);

/* FUN_003503f0 0x3503F0, 128 bytes */
void FUN_003503f0(void)
{
    net_startScreenExitFade(FUN_00350400);
}

void FUN_00350400(void)
{
    g_1ddfe48 = 0;
    g_9e9478 = 0x10000;
    g_9bdae0 |= 2;
    g_1ddfe40 = 0;
    g_gameMode = 14;
    file_invalidateLoadCache();
    FUN_00301ae0(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
