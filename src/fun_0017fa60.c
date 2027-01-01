#include "symbols.h"
extern void actor_startPartnerAnim(char *p);
extern void actor_recordLinkedPair(char *p, int a);
extern void actor_updateFlagHandlers(char *p);

/* actor_updatePartnerCountdown 0x17FA60, 320 bytes */
/* desc: Counts down two byte timers on the side member's actor, then runs its state checks and starts any resulting animation. */
void actor_updatePartnerCountdown(char *obj)
{
    char *p = (char *)side_getMemberTask(*(int *)(*(int *)(obj + 16) + 220))[4];
    short r;
    if (p[1406] > 0) {
        p[1406]--;
        if (p[1406] == 0) {
            *(int *)(p + 624) |= 0x600;
            p[1406] = -1;
            *(unsigned short *)(p + 1332) |= 0x400;
        }
    }
    actor_runPreUpdate(p);
    p[1405]--;
    if (p[1405] == 0) {
        if (*(unsigned short *)(p + 1332) & 0x40) {
            *(unsigned short *)(p + 1332) &= 0xffbf;
            *(unsigned short *)(p + 1332) |= 0x2000;
            actor_recordLinkedPair(p, *(unsigned short *)(p + 1332));
        }
        if (*(int *)(p + 1172) & 1) {
            *(int *)(p + 1328) |= 0x80000000;
        }
        if (*(int *)(p + 1172) & 0x200) {
            *(char *)(p + 246) = 2;
        } else {
            *(char *)(p + 246) = *(unsigned char *)(p + 1407);
        }
    }
    r = actor_runStateChecks(p);
    if (r != -1) {
        *(short *)(p + 240) = r;
        actor_startPartnerAnim(p);
    }
    actor_updateFlagHandlers(p);
}
