#include "symbols.h"

extern void actor_updateAnimFreeze(char *p, int v);
extern void actor_stepAnim(char *p, int v);
extern void actor_updatePosition(char *p, char *q, int v);
extern void actor_stepShake(short *p);
extern void callQueueB_flush(char *p);
extern void callQueueA_flush(char *p);

/* fun_00156520 0x156520, 112 bytes */
/* desc: Runs one frame of an effect actor: freeze flags, animation, position, shake and call queues. */
int fx_stepFrame(int unused, Actor *p, int v)
{
    actor_updateAnimFreeze(((char *)p), v);
    actor_stepAnim(((char *)p), v);
    actor_updatePosition(((char *)p), ((char *)p) + 0x268, p->flipFlags);
    actor_stepShake((short *)(((char *)p) + 0x5F8));
    callQueueB_flush(((char *)p));
    callQueueA_flush(((char *)p));
    return 0x80;
}
