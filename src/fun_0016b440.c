#include "symbols.h"
extern void actor_resetScriptState(void *);

extern void side_getMemberActor(int);
extern char *side_getPointActor(int a);
extern unsigned *actor_getAnimScript(int a, unsigned short b, unsigned char c);

/* bullet_startPendingAnim 0x16B440, 192 bytes */
#pragma push
#pragma opt_propagation off
/* desc: applies pending anim h0f0 for bullet/effect tasks and resets flags */
void bullet_startPendingAnim(Actor *p)
{
    unsigned id;
    unsigned char *q;
    id = p->pendingAnimId;
    q = (unsigned char *)((char *)p) + 0x314;
    side_getMemberActor(p->id);
    side_getPointActor(p->id);
    actor_getAnimScript(p->id, p->charId, p->animScriptSet);
    q[0x8b] |= 0x3f;
    p->flags270 &= 0x600;
    actor_resetScriptState(((char *)p));
    p->prevAnimId = p->animId;
    p->animId = id;
    p->pendingAnimId = 0xffff;
    p->jumpAnimId = 0xffff;
    p->queuedMoveId = 0xffff;
    p->flags498 |= 0x20;
    p->flags490 &= ~1;
    p->flags490 &= ~2;
    p->moveAttrType = 0;
}
#pragma pop
