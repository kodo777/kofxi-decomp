#include "symbols.h"

extern void FUN_0015f0a0(char *p, int v);
extern void FUN_0015ef80(char *p, int v);
extern void actor_updatePosition(char *p, char *q, int v);
extern void actor_stepShake(char *p);
extern void callQueueB_flush(char *p);
extern void callQueueA_flush(char *p);

/* fun_0017e790 0x17E790, 112 bytes */
/* desc: Runs the actor flag update, animation step, position update and shake, then flushes both call queues. */
void actor_stepAnimAndMove(char *p, int v)
{
    FUN_0015f0a0(p, v);
    FUN_0015ef80(p, v);
    actor_updatePosition(p, p + 0x268, *(unsigned char *)(p + 0x8c));
    actor_stepShake(p + 0x5f8);
    callQueueB_flush(p);
    callQueueA_flush(p);
}
