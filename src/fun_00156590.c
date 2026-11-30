#include "symbols.h"

extern void actor_addToDrawQueue(int a);
extern void actor_runPostUpdate(int a);
extern void actor_queueCollision(int a);
extern void actor_updateColorEffect(int a);

/* FUN_00156590 0x156590, 80 bytes */
int FUN_00156590(int unused, int arg)
{
    actor_addToDrawQueue(arg);
    actor_runPostUpdate(arg);
    actor_queueCollision(arg);
    actor_updateColorEffect(arg);
    return 0x80;
}
