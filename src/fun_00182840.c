#include "symbols.h"
#include "actor.h"

typedef struct { unsigned short v; } H;
extern int actor_getSide(int);
extern void FUN_00182320(void *);
extern void FUN_0018b5a0(void *, int);
extern void FUN_0017e980(void *);
extern void FUN_00141a70(void *);
extern void FUN_00182330(void *, int);

/* FUN_00182840 0x182840, 400 bytes */
void FUN_00182840(int *arg)
{
    Actor *o = (Actor *)arg[4];
    unsigned char *p = (unsigned char *)o;
    unsigned short k = *(short *)(p + 0x50C) - 288;
    short *t;
    int i;
    if (k < 16) {
        t = (short *)g_9bb848;
        *(short **)(p + 0x510) = (short *)((char *)t + (short)((unsigned int)((H *)((k << 1) + g_9bb848))[1].v >> 1) * 2);
        if ((unsigned int)(*(short *)(p + 0x50C) - 293) < 2) {
            i = actor_getSide(o->id) & 0xff;
            g_sides[i].b07 = 0;
            FUN_0018b5a0(o, i);
        }
    } else {
        t = (short *)g_9bb850;
        *(short **)(p + 0x510) = (short *)((char *)t + (short)((unsigned int)((H *)(((unsigned short)(k - 16) << 1) + g_9bb850))[1].v >> 1) * 2);
    }
    FUN_0017e980(o);
    *(void **)(p + 0x544) = (void *)FUN_00182320;
    *(unsigned char *)(p + 0x540) = 1;
    o->state &= 0x1C;
    o->flags490 &= 0x3000;
    o->flags494 &= 0x101A0;
    o->flags270 &= 0x600;
    if (!(p[0x4F0] & 0x80))
        p[0x8C] &= 0xC3;
    o->flags494 |= 1;
    FUN_00141a70(o);
    FUN_00182330(o, 1);
    *(unsigned int *)(p + 0x530) |= 0x80000000;
    p[0x514] = 0;
}
