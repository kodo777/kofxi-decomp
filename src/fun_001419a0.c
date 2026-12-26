#include "symbols.h"

extern void actor_updateTurnFlag(char *);
extern void bullet_startPendingAttackAnim(char *);

/* bullet_commandControlTask 0x1419A0, 208 bytes */
/* desc: Per-frame control task of script-created bullets that advances their command and deletes them when finished. */
void bullet_commandControlTask(char *arg0)
{
    Actor *p = *(Actor **)(arg0 + 0x10);
    short r;
    unsigned short u;

    p->flags494 &= 0xFDFFFFFF;
    p->flags498 &= ~0x20;
    p->flags498 &= ~0x80;
    actor_updateTurnFlag((char *)p);
    bullet_handleContact((Actor *)p);
    if (p->releaseFlags & 0x8000) {
        bullet_deleteControlTask(arg0);
        return;
    }
    r = actor_checkFlagBranches((char *)p);
    if (r != -1) {
        p->pendingAnimId = r;
        bullet_startPendingAttackAnim((char *)p);
    }
    u = p->jumpAnimId;
    if (u != 0xffff) {
        p->pendingAnimId = u;
        bullet_startPendingAttackAnim((char *)p);
    }
}
