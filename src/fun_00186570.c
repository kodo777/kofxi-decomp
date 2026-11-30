#include "symbols.h"
extern short actor_checkInterrupts(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* actor_runMemberState8 0x186570, 240 bytes */
/* desc: Handler for member state 8 in g_tbl_363bc0: runs interrupt, flag-branch and queued-move checks and, if none fires, the
 * offscreen animation check. */
void actor_runMemberState8(char *obj)
{
    char *p;
    unsigned char notDone = 1;
    short r;
    p = *(char **)((char *)side_getMemberTask(*(int *)(*(int *)(obj + 16) + 220)) + 16);
    actor_runPreUpdate(p);
    r = actor_checkInterrupts(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
        notDone = 0;
    }
    if (notDone) {
        r = actor_checkFlagBranches(p);
        if (r != -1) {
            *(short *)(p + 240) = r;
            actor_startPartnerAnim(p);
            notDone = 0;
        }
    }
    if (notDone) {
        unsigned short u = *(unsigned short *)(p + 242);
        if (u != 0xffff) {
            *(short *)(p + 240) = u;
            actor_startPartnerAnim(p);
            notDone = 0;
        }
    }
    if (notDone) {
        actor_startAnimIfOffscreen(p);
    }
    actor_updateFlagHandlers(p);
}
