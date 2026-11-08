#include "symbols.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

/* FUN_00170150 0x170150, 224 bytes */
void FUN_00170150(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    int j;
    unsigned int t;
    FUN_0016b500(obj);
    FUN_0016b700(obj);
    t = obj->state & 0x80800001;
    obj->state = t;
    obj->state = t | 0x20000;
    obj->b8c |= 0x3c;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    t = (obj->id & 0xc) >> 2;
    j = (unsigned char)t;
    *(short *)(g_9bdb7e + j * 0x248) = 1200;
    FUN_0017ec50(obj, j);
    FUN_00141b90(obj);
}
