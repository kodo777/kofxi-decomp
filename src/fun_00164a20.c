#include "symbols.h"
#include "actor.h"

/* bullet_deleteObjectTask 0x164A20, 128 bytes */
/* desc: marks the work dead, clears the side w100 slot and deletes the task */
void bullet_deleteObjectTask(int *p)
{
    Actor *q = (Actor *)p[4];
    if (q) {
        q->releaseFlags |= 0x8000;
        {
            int idx = q->slot5e4;
            if (!(idx <= -1)) {
                g_sides[(q->id & 0xC) >> 2].w100[idx] = 0;
            }
        }
        p[4] = 0;
        task_destroy(p);
    }
}
