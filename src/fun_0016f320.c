#include "symbols.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern void FUN_0017ec50(void *);
extern void FUN_00141b90(void *);

/* FUN_0016f320 0x16F320, 176 bytes */
void FUN_0016f320(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    FUN_0016b500(obj);
    obj->state &= 0x8080c001;
    i = (obj->id & 0xc) >> 2;
    obj->state |= 0xc000;
    obj->b8c |= 0x3c;
    obj->h3a4 |= 0x80;
    *(short *)(g_9bdb86 + i * 0x248) = 600;
    obj->flags270 = 4;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
