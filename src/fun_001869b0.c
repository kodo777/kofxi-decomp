#include "symbols.h"

extern char *side_getMemberActor(int a);
extern int actor_isAnimEnd(char *p);
extern int actor_runBasicStateChecks_3(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* actor_runMemberState12 0x1869B0, 224 bytes */
/* desc: Handler for member state 12 in g_tbl_363bc0: sets byte 0xf6 under certain conditions, then runs the third basic state
 * check table. */
void actor_runMemberState12(char *obj)
{
    char *p = side_getMemberActor(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    actor_runPreUpdate(p);
    if (*(unsigned short *)(p + 236) == 0x49) {
        if (actor_isAnimEnd(p + 616)) {
            *(char *)(p + 246) = 2;
        }
    } else if (*(unsigned short *)(p + 236) == 0) {
        *(char *)(p + 246) = 2;
    } else if (*(unsigned short *)(p + 236) == 5) {
        *(char *)(p + 246) = 2;
    } else if (*(int *)(p + 1172) & 0x200) {
        *(char *)(p + 246) = 2;
    }
    r = actor_runBasicStateChecks_3(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
    }
    actor_updateFlagHandlers(p);
}
