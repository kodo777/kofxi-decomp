#include "symbols.h"
extern short actor_isAnimEnd(char *p);
extern short actor_checkInterrupts(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* actor_runMemberState7 0x186450, 288 bytes */
/* desc: Handler for member state 7 in g_tbl_363bc0: chains move 0x50 into 0x95 when its animation ends, otherwise runs interrupt,
 * flag-branch and queued-move checks. */
void actor_runMemberState7(char *obj)
{
    char *p;
    unsigned char notDone = 1;
    short r;
    p = *(char **)((char *)side_getMemberTask(*(int *)(*(int *)(obj + 16) + 220)) + 16);
    actor_runPreUpdate(p);
    if (*(unsigned short *)(p + 236) == 0x50 && actor_isAnimEnd(p + 0x268) > 0) {
        *(char *)(p + 246) = 6;
        *(short *)(p + 240) = 0x95;
        actor_startPartnerAnim(p);
        notDone = 0;
    }
    if (notDone) {
        r = actor_checkInterrupts(p);
        if (r != -1) {
            *(short *)(p + 240) = r;
            actor_startPartnerAnim(p);
            notDone = 0;
        }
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
        }
    }
    actor_updateFlagHandlers(p);
}
