#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_loadVelAccel(int, int, int, int, int);
extern void actor_resetBranchContactState(void *, int);

typedef struct { char a[0x248]; } Row;
typedef struct { char pad[0x507]; unsigned char b; } V507;

/* actor_enterState4000Slot55 0x16E550, 448 bytes */
/* desc: State entry handler (g_3631c0 slots 55 and 59) that sets state bit 0x4000, sets the side and member timers and selects a
 * flags498 bit from b507. */
void actor_enterState4000Slot55(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    int k;
    unsigned char t;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80804001;
    k = (obj->id & 0xC) >> 2;
    *(short *)&((Row *)((char *)g_sides + 0x2e))[k] = 1200;
    obj->state |= 0x4000;
    actor_loadVelAccel(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->flipFlags |= 0x3C;
    obj->collisionFlags |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, i);
    obj->flags498 &= 0xFFFE7FFF;
    t = *((unsigned char *)obj + 0x507);
    if (t == 0) {
        obj->flags498 |= 0x8000;
    } else if (t == 1) {
        obj->flags498 |= 0x10000;
    }
    ((V507 *)obj)->b = 0xFF;
    (*(unsigned short *)&((Row *)((char *)g_sides + 0x1a))[k])++;
    ((short *)&((Row *)((char *)g_sides + 0x30))[(obj->id & 0xC) >> 2])[(obj->id & 0x30) >> 4] = 1200;
    obj->s4d4 = 0;
    actor_resetScriptState(obj);
}
