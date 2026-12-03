#include "symbols.h"

extern void actor_startPartnerAnim(void *p);
extern void actor_updateFlagHandlers(void *p);
extern short actor_isAnimEnd(void *p);
extern short actor_runBasicStateChecks(void *p);

/* actor_runMemberState3 0x186660, 320 bytes */
/* desc: Handler for member state 3 in g_tbl_363bc0: sets byte 0xf6 on certain animation ends or flags, then runs the basic state
 * checks. */
void actor_runMemberState3(void *arg0)
{
    char *s0;
    unsigned short st;
    short r;

    s0 = *(char **)((char *)side_getMemberTask(*(unsigned *)(*(char **)((char *)arg0 + 0x10) + 0xdc)) + 0x10);
    actor_runPreUpdate(s0);
    st = *(unsigned short *)(s0 + 0xec);
    if (st == 0x41) {
        if (actor_isAnimEnd(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0x45) {
        if (actor_isAnimEnd(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0x4d) {
        if (actor_isAnimEnd(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0) {
        s0[0xf6] = 2;
    } else if (st == 5) {
        s0[0xf6] = 2;
    } else {
        if (*(int *)(s0 + 0x494) & 0x200)
            s0[0xf6] = 2;
    }
    r = actor_runBasicStateChecks(s0);
    if (r != -1) {
        *(short *)(s0 + 0xf0) = r;
        actor_startPartnerAnim(s0);
    }
    actor_updateFlagHandlers(s0);
}
