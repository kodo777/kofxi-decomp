#include "symbols.h"

extern char *side_getMemberActor(int a);
extern int FUN_001601a0(char *p);
extern int actor_runBasicStateChecks_3(char *p);
extern void actor_startPartnerAnim(char *p);
extern void actor_updateFlagHandlers(char *p);

/* FUN_001869b0 0x1869B0, 224 bytes */
void FUN_001869b0(char *obj)
{
    char *p = side_getMemberActor(*(int *)(*(int *)(obj + 16) + 220));
    short r;
    FUN_00186e70(p);
    if (*(unsigned short *)(p + 236) == 0x49) {
        if (FUN_001601a0(p + 616)) {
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
