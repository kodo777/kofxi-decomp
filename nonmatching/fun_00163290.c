/* NON-MATCHING best attempt: best 93.4%: (93.1->93.4) unsigned char six flag + if (six) tests gives the target daddiu s6,zero,1 (uchar with six != 0 added an andi s6,s2,0xff join copy, 89.6%). Left: register colouring, not the scheduler rule: i (andi s0,0xff) gets s3 and i*4 s2 (target i=s2, i*4=s3); the second task_create arg/d1-store order difference is a post-colouring consequence (ours must read i*4 from s2 before sll s2 = i*0x248 overwrites it, an anti-dependence the target lacks), so ties/height are not what breaks. Declaring i first moved it to s4 (93.2%); next try i declared after q (last), or indexing by side directly without i. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define side_countFreeExtraSlots FUN_00162ff0_shared_h
#define side_findFreeExtraSlot FUN_00163080_shared_h
#define actor_partnerInitWork FUN_00163500_shared_h
#define actor_partnerFollowTask FUN_00163940_shared_h
#define side_getSlot1Actor FUN_00189ef0_shared_h
#define task_create task_create_shared_h
#include "symbols.h"
#undef side_countFreeExtraSlots
#undef side_findFreeExtraSlot
#undef actor_partnerInitWork
#undef actor_partnerFollowTask
#undef side_getSlot1Actor
#undef task_create

typedef struct O163290 { char pad[0x10]; char *p; } O163290;
extern O163290 *task_create();
extern short side_countFreeExtraSlots(unsigned);
extern int side_findFreeExtraSlot(unsigned);
extern unsigned char *side_getSlot1Actor(int);
extern void actor_partnerInitWork(O163290 *, void *);
extern void task_destroy(void *);
extern void FUN_00141cf0();
extern void actor_partnerTask();
extern void actor_partnerFollowTask();
extern int g_361ef0[];
extern int g_361f00[];
extern char s_3dd428[];
extern char s_3dd438[];

/* FUN_00163290 0x163290, 624 bytes */
O163290 *FUN_00163290(O163290 *arg, int b, short dx, short dy)
{
    unsigned char six = 0;
    char *pd = arg->p;
    unsigned char side = (*(unsigned *)(pd + 0xdc) & 0xc) >> 2;
    O163290 *t1, *t2;
    char *d1, *d2;
    int slot;
    int i;
    unsigned char *q;

    if (side_countFreeExtraSlots(*(unsigned *)(pd + 0xdc)) == 0)
        return 0;
    q = side_getSlot1Actor((*(unsigned *)(pd + 0xdc) & 0xc) >> 2);
    if (q != 0 && q[((*(unsigned *)(pd + 0xdc) & 0x30) >> 4) + 4] == 5)
        six = 1;
    if (six) {
        i = side;
        t1 = task_create(actor_partnerFollowTask, s_3dd428, g_361ef0[i], 0x60c, arg);
    } else {
        i = side;
        t1 = task_create(actor_partnerTask, s_3dd428, g_361ef0[i], 0x60c, arg);
    }
    if (t1 == 0)
        return 0;
    slot = side_findFreeExtraSlot(*(unsigned *)(pd + 0xdc));
    ((O163290 **)((char *)&g_sides[0].pad84[0xc] + i * 0x248))[slot] = t1;
    d1 = t1->p;
    *(unsigned *)(d1 + 0xdc) = *(unsigned char *)(pd + 0xdc) | 0x8000;
    *(unsigned char *)(d1 + 0x5f1) = slot;
    t2 = task_create(FUN_00141cf0, s_3dd438, g_361f00[i], 0x60c, arg);
    if (t2 == 0) {
        task_destroy(t1);
        return 0;
    }
    ((O163290 **)((char *)g_sides[0].wa8 + i * 0x248))[slot] = t2;
    d2 = t2->p;
    *(O163290 **)(d2 + 0x5dc) = t2;
    *(short *)(d2 + 0xea) = b & 0xff;
    *(unsigned char *)(d2 + 0x5f1) = slot;
    actor_partnerInitWork(t2, arg);
    if (six)
        *(short *)(d2 + 0xf2) = 0xb;
    else
        *(short *)(d2 + 0xf2) = 0;
    *(short *)d2 = *(short *)d2 + dx;
    *(short *)(d2 + 2) = *(short *)(d2 + 2) + dy;
    return t2;
}
