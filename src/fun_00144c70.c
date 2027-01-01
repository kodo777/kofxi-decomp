#include "symbols.h"
extern int bullet_updateOutcode(char *a);

extern int *actor_getOwnerActor(char *a);
extern void callQueueB_flush(char *a);
extern void callQueueA_flush(char *a);
extern void actor_stepAnim(char *a, int b);
extern void actor_updatePosition(char *a, char *b, int c);
extern void actor_stepShake(char *a);
extern void actor_addToDrawQueue(char *a);
extern void actor_runPostUpdate(char *a);
extern void actor_queueCollision(char *a);
extern void actor_updateColorEffect(char *a);
extern void actor_stepAnimSubScript(Actor *a);

/* bullet_stepAndDraw 0x144c70, 416 bytes */
/* desc: Steps a bullet's animation, position and shake, returns 0x20 when it leaves the screen bounds, otherwise flushes both call
 * queues and queues its draw and collision. */
int bullet_stepAndDraw(void *unused, Actor *p, int b)
{
    if (p->id & 0x1402800) {
        if (*(int *)((char *)actor_getOwnerActor(((char *)p)) + 0x494) & 0x8000000) {
            p->flags270 |= 0x18000;
        } else {
            p->flags270 &= 0xfffe7fff;
        }
    }
    actor_stepAnim(((char *)p), b);
    {
        short dy = p->posY - p->rangeBaseY;
        p->rangeOffsetX += (short)(p->posX - p->rangeBaseX);
        p->rangeOffsetY += dy;
    }
    actor_updatePosition(((char *)p), ((char *)p) + 0x268, p->flipFlags);
    actor_stepShake(((char *)p) + 0x5f8);
    if (p->id & 0x1e03c00) {
        p->outcodeBits = bullet_updateOutcode(((char *)p));
    } else {
        p->outcodeBits = 0;
    }
    p->outcodeIgnoreMask &= 0xfff;
    if (p->outcodeBits & ~p->outcodeIgnoreMask & 0xffff) {
        return p->jumpAnimId != 0xffff ? 0 : 0x20;
    }
    bullet_updateOutcode(((char *)p));
    callQueueB_flush(((char *)p));
    callQueueA_flush(((char *)p));
    actor_addToDrawQueue(((char *)p));
    actor_runPostUpdate(((char *)p));
    actor_queueCollision(((char *)p));
    actor_updateColorEffect(((char *)p));
    actor_stepAnimSubScript(p);
    return 0;
}
