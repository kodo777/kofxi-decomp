#include "symbols.h"

extern unsigned char *task_getParentWork(void *p);
extern unsigned char *side_getMemberActor();
extern void actor_addToDrawQueue();
extern void actor_queueCollision();

/* aft_ghostTask 0x162940, 240 bytes */
/* desc: AFT ghost task that counts down the ghost's lifetime and depth while the owner is not frozen, then draws it and queues its
 * collision. */
void aft_ghostTask(unsigned char *a0)
{
    unsigned char *t = task_getParentWork(a0);
    unsigned char *p;
    if (t[16] & 1) {
        task_destroy(a0);
    } else {
        p = *(unsigned char **)(a0 + 16);
        if (*(unsigned short *)(p + 614) == 0) {
            task_destroy(a0);
        } else {
            if ((*(unsigned int *)(side_getMemberActor(*(int *)(p + 220)) + 624) & 0x3000) == 0) {
                *(unsigned short *)(p + 614) = *(unsigned short *)(p + 614) - 1;
                *(float *)(p + 4) = *(float *)(p + 4) - 0.001f;
            }
            p[686] = 0;
            p[726] = 0;
            p[766] = 0;
            actor_applyCamOffsetX((Actor *)p);
            actor_addToDrawQueue(p);
            if (t[16] & 2) {
                actor_queueCollision(p);
            }
        }
    }
}
