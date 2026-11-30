#include "symbols.h"

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern char *side_getMemberActor(int a);
extern void actor_updateTurnFlag(char *);
extern void actor_partnerTask(int);

/* actor_partnerFollowTask 0x163940, 272 bytes */
/* desc: task state copying the owner's x and facing to the linked actor until an owner flag clears */
void actor_partnerFollowTask(int arg)
{
    char *p;
    char *o;
    short r;
    int t = *(int *)(arg + 16);

    o = *(char **)(side_getExtraTaskByIndex(*(unsigned *)(t + 220), *(unsigned char *)(t + 1521)) + 16);
    p = side_getMemberActor(*(int *)(o + 220));
    actor_updateTurnFlag(o);
    *(short *)o = *(short *)p;
    *(int *)(o + 72) = 0;
    *(unsigned char *)(o + 140) = *(unsigned char *)(p + 140);
    r = actor_checkFlagBranches(o);
    if (r != -1) {
        *(unsigned short *)(o + 240) = r;
        actor_startExtraAnim((Actor *)(o));
    } else {
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            actor_startExtraAnim((Actor *)(o));
        }
        if (*(unsigned *)(p + 1164) & 0x8000) {
            *(unsigned *)(o + 624) |= 4;
            *(unsigned short *)(o + 932) |= 0x80;
        } else {
            *(unsigned *)(o + 624) &= ~4;
            *(unsigned short *)(o + 932) &= ~0x80;
            scene_change(actor_partnerTask, arg);
        }
    }
}
