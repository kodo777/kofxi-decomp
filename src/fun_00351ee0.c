#include "symbols.h"
extern void FUN_00224c60(int a, int b, int c);

extern int g_3d40a0;
extern int g_3d41e0;
extern void FUN_002099d0(void (*fn)(void));

/* net_resultSendInit 0x351EE0, 64 bytes */
/* desc: issues the server request after a net battle and moves to the wait state */
void net_resultSendInit(void)
{
    FUN_00224c60(g_3d40a0, g_3d40a8, g_3d41e0);
    FUN_002099d0(net_resultSendWaitLoop);
}
