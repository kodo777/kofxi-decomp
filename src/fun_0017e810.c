#include "symbols.h"

extern void actor_runPostUpdate(int a);
extern void FUN_00184840(int a);
extern void actor_queueCollision(int a);
extern void actor_updateColorEffect(int a);

/* FUN_0017e810 0x17E810, 64 bytes */
void FUN_0017e810(int a)
{
    actor_runPostUpdate(a);
    FUN_00184840(a);
    actor_queueCollision(a);
    actor_updateColorEffect(a);
}
