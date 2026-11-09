/* NON-MATCHING best attempt: best 99.7%: only li t0,600 (h36 store const) vs addiu v1,%lo(g_9bdb80) schedule order differs; tried store order permutations, i computed earlier, 4d4/++ swap, Side struct access (worse) */
#include "symbols.h"
#include "actor.h"

extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern unsigned char g_9bdb57[], g_9bdb7e[], g_9bdb80[], g_9bdb68[], g_9bdb86[];
extern void FUN_0017ec50(void *);
extern void FUN_00141b90(void *);

/* FUN_00170350 0x170350, 304 bytes */
void FUN_00170350(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    FUN_0016b700(obj);
    obj->state |= 0x20000;
    obj->b8c &= 0xc3;
    obj->flags498 |= 0x01000000;
    i = (obj->id & 0xc) >> 2;
    /* best attempt 99.7%: only the order of `li t0,600` vs `addiu v1,%lo(g_9bdb80)` differs */
    *(short *)(g_9bdb86 + i * 0x248) = 600;
    *(short *)(g_9bdb7e + i * 0x248) = 1200;
    *(short *)(g_9bdb80 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    *(unsigned short *)(g_9bdb68 + i * 0x248) += 1;
    obj->flags270 &= 0x600;
    g_9bdb57[(actor_getSide(obj->id) & 0xff) * 0x248] = 0;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
