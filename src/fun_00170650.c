#include "symbols.h"
extern void FUN_00141b90(void *);
#include "scene.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *);

/* FUN_00170650 0x170650, 304 bytes */
void FUN_00170650(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    short *p2 = (short *)((char *)obj + 2);
    FUN_0016b500(obj);
    FUN_0016b700(obj);
    obj->state &= 0x80800001;
    obj->state |= 0x20000;
    obj->b8c &= 0xc3;
    *p2 = 0x2a0;
    i =(obj->id & 0xc) >> 2;
    *(short *)((char *)&g_sides[0].h36 + i * 0x248) = 600;
    *(short *)((char *)&g_sides[0].h2e + i * 0x248) = 1200;
    *(short *)((char *)&g_sides[0].h30 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    obj->flags270 &= 0x600;
    *((unsigned char *)&g_sides[0].b07 + (actor_getSide(obj->id) & 0xff) * 0x248) = 0;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
