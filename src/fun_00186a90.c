#include "symbols.h"

extern char *side_getMemberActor(int a);
extern int actor_runBasicStateChecks_4(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* actor_runMemberState13 0x186A90, 112 bytes */
/* desc: Handler for member state 13 in g_tbl_363bc0: runs the fourth basic state check table and the offscreen animation check. */
void actor_runMemberState13(char *obj)
{
    char *p = side_getMemberActor(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    actor_runPreUpdate(p);
    r = actor_runBasicStateChecks_4(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
    }
    actor_startAnimIfOffscreen(p);
    actor_updateFlagHandlers(p);
}
