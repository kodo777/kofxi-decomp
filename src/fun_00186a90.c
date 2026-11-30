#include "symbols.h"

extern char *side_getMemberActor(int a);
extern int actor_runBasicStateChecks_4(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* FUN_00186a90 0x186A90, 112 bytes */
void FUN_00186a90(char *obj)
{
    char *p = side_getMemberActor(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    FUN_00186e70(p);
    r = actor_runBasicStateChecks_4(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
    }
    actor_startAnimIfOffscreen(p);
    actor_updateFlagHandlers(p);
}
