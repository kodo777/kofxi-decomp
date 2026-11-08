#include "symbols.h"
#include "actor.h"

extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern unsigned char g_9bdb57[], g_9bdb7e[], g_9bdb80[], g_9bdb68[];
extern void FUN_0017ec50(void *);
extern void FUN_00141b90(void *);

/* FUN_00170030 0x170030, 288 bytes */
void FUN_00170030(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    FUN_0016b700(obj);
    obj->state |= 0x20000;
    obj->b8c &= 0xc3;
    obj->flags498 |= 0x800000;
    obj->flags270 &= 0x600;
    g_9bdb57[(actor_getSide(obj->id) & 0xff) * 0x248] = 0;
    i = (obj->id & 0xc) >> 2;
    *(short *)(g_9bdb7e + i * 0x248) = 1200;
    *(short *)(g_9bdb80 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    *(unsigned short *)(g_9bdb68 + i * 0x248) += 1;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
