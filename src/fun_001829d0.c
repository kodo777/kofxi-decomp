#include "symbols.h"

extern void actor_recordLinkedPair(Actor *p, unsigned short flags);
extern void actor_stepBranchScript(Actor *a, unsigned char on);

/* actor_updateBranchScriptTask 0x1829D0, 656 bytes */
/* desc: Actor task function for animations driven by a branch script: steps animation and movement, obeys the current branch
 * entry's bits (blink countdown, linked pair, ground snap) and advances the branch script. */
void actor_updateBranchScriptTask(Task *t)
{
    Actor *p;
    Actor *q;
    int w;
    int unused = 0;
    unsigned char c;
    int i;
    Task *m;
    Actor *o;
    int unusedX;

    p = (Actor *)t->work;
    actor_stepAnimAndMove((char *)p, (int)t);
    if (p->contactResultBits & 0xC0) {
        if (p->contactResultBits & 0x40) {
            if (!p->velY) {
                p->velX = 0;
                p->accelX = 0;
            } else {
                p->contactResultBits &= ~0xC0;
            }
        } else {
            p->velX = 0;
            p->accelX = 0;
        }
    }
    if (p->branchEntryBits & 0x4000) {
        if (p->c57c > -1) {
            if (!p->c57c--) {
                p->b0f6 = 14;
                p->jumpAnimId = 173;
                p->koDizzyCrushBits |= 0x10;
            } else if (p->c57c & 2) {
                actor_queueDraw(p);
                if (p->c57c == 30) {
                    for (i = 0; i < g_sides[(p->id & 12) >> 2].b05; i++) {
                        c = (&g_sides[(p->id & 12) >> 2].b28)[i];
                        m = (Task *)g_sides[(p->id & 12) >> 2].memberPtr[c];
                        if (m) {
                            o = (Actor *)m->work;
                            if (!(o->koDizzyCrushBits & 0x80)) {
                                switch (i) {
                                case 1:
                                    p->flags498 |= 0x200000;
                                    break;
                                case 2:
                                    p->flags498 |= 0x400000;
                                    break;
                                }
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        actor_queueDraw(p);
    }
    if (p->branchEntryBits & 0xC0) {
        w = (p->branchEntryBits >> 6) << 2;
        actor_recordLinkedPair(p, w & 12);
    } else {
        actor_recordLinkedPair(p, 0);
    }
    if (p->branchEntryBits & 0x100) {
        p->posY = 672;
        p->branchEntryBits &= ~0x100;
    }
    if (p->branchEntryBits & 0x200) {
        q = (Actor *)p->contactActor;
        if (q) {
            q->posY = 672;
            q->branchEntryBits &= ~0x200;
        }
    }
    if (!(p->flags494 & 0x08000000)) {
        actor_stepBranchScript(p, 0);
    }
    actor_finishFrameUpdate((int)p);
}
