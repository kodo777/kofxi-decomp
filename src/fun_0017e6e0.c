#include "symbols.h"
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* actor_updatePartnerBranches 0x17E6E0, 160 bytes */
/* desc: Fetches the side member's actor and starts the partner animation chosen by its flag branches or its queued one. */
void actor_updatePartnerBranches(char *obj)
{
    char *p = (char *)side_getMemberTask(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    p = *(char **)(p + 16);
    actor_runPreUpdate(p);
    r = actor_checkFlagBranches(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
    }
    if (r == -1) {
        unsigned short t = *(unsigned short *)(p + 242);
        if (t != 0xffff) {
            *(unsigned short *)(p + 240) = t;
            actor_startPartnerAnim(p);
            *(unsigned short *)(p + 242) = 0xffff;
        }
    }
    actor_updateFlagHandlers(p);
}
