#include "symbols.h"

typedef struct Ctrl {
    int kind;
    unsigned int count;
} Ctrl;

typedef struct TimerNode {
    int pad0;
    struct TimerNode *next;
    Ctrl *ctrl;
    int flags;
    unsigned int timer;
} TimerNode;

typedef struct TimerOwner {
    char pad0[0x14];
    TimerNode *head;
} TimerOwner;

void stage_scrollAnimTexture(Ctrl *c);

/* FUN_0030c700 0x30C700, 128 bytes */
void FUN_0030c700(TimerOwner *o)
{
    TimerNode *n = o->head;
    if (n != 0) {
        do {
            if (!(n->flags & 0x10000000)) {
                unsigned int t = n->timer + 1;
                n->timer = t;
                if (t >= n->ctrl->count) {
                    stage_scrollAnimTexture(n->ctrl);
                    n->timer = 0;
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
