/* The network library (gss*, netIF: online versus over the network adapter). The port has no network adapter and, by the
   project's rule, the network library code is neither decompiled nor recompiled: these are no-ops modelling "no adapter".
   net_initState (0x3431F0) calls them at boot and ignores their results; the game reaches the rest only from the network
   menus. A function the game later depends on traps as an ordinary stub until it gets an entry here. */
#include "ps2rt.h"

int FUN_00225ef8(int level) { (void)level; return 0; }                            /* gssSetDgLevel: debug print level */
int FUN_00220150(int a, int b, int c, int d, int e, int f)                        /* netIFSetParam: EE stack thread params */
{ (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; return 0; }
int FUN_00224798(void) { return 0; }                                              /* gssInit */
int FUN_002eb928(int a, int b, void *work, int size)                              /* gssMatchInit(users, ?, work, 0xA000) */
{ (void)a; (void)b; (void)work; (void)size; return 0; }
void FUN_00225f58(void) { }   /* gss debug print '[%s:%d]' + message (scePrintf): debug console only */
