/* NON-MATCHING best attempt: best 84.1%: rule part = Memory/alias: the target's lbu g_9bdae0 sits after sw g_9e9478 because that store may alias (pointer access); a raw constant-address store *(unsigned int *)0x9E9478 = 0x10000 reproduces the order (84.1%, saved), but loses the %hi/%lo(g_9e9478) reloc and its lui is materialised separately (lui 0x9f takes v0, g_9bdae0 lui hoisted into v1; target: lui v1 g_9e9478, lui v0 g_9bdae0). Named-symbol forms fold back to a named global and the lbu is hoisted again by height (rule 3): ((unsigned*)&g_9e9478)[0], *(int*)&g_9e9478 (both 83.8-84%), volatile casts (67.6%). Next: find the symbol-based may-alias form the original used (g_9e9478 as part of an address-taken struct/array of 4 flag bytes, e.g. declare it as an array or struct in symbols.h and write member/whole word through it), or a pointer local loaded from a global */
#include "symbols.h"

extern void net_startScreenExitFade(void (*)(void));
extern void file_invalidateLoadCache(int, int);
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
    unsigned char t;

    g_1ddfe48 = 0;
    *(unsigned int *)0x9E9478 = 0x10000; /* g_9e9478 through a pointer: orders the lbu after it */
    t = g_9bdae0;
    g_1ddfe40 = 0;
    g_gameMode = 14;
    g_9bdae0 = t | 2;
    file_invalidateLoadCache(14, t);
    FUN_00301ae0(0, 9);
    gfx_initUiQuadBuffers();
    net_startMatchModeSetup(0);
}
