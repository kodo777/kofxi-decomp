/* NON-MATCHING best attempt: best 95.6%: 'mask &=; notDone=0; f6=8' order in the 0x9f/flag else block fixes its li 8 placement (94.1 -> 95.6). Left: notDone gets s3 and the s3 ptr gets s1 (target s1/s3, the opposite), and the st==0 / st==5 else blocks still put lui in the bnel delay slot as v0 (target v1, li 8 first). Tried: notDone declared after the pointers 93.0% (shifts s2 too); f6=8 first in the 0/5 else blocks 87.8% (+8 bytes, breaks shared tails); mask-first in the 0/5 blocks not tried. Mostly register allocation: permuter candidate */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_runPartnerChecks FUN_0018b070_shared_h
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_runPreUpdate FUN_00186e70_shared_h
#define actor_runPartnerChecks FUN_0018b070_shared_h
#include "symbols.h"
#undef actor_runPreUpdate
#undef actor_runPartnerChecks
#undef actor_runPartnerChecks
#include "scene.h"

extern void actor_startPartnerAnim(void *p);
extern void actor_runPreUpdate(void *p);
extern void actor_updateFlagHandlers(void *p);
extern int actor_runPartnerChecks(void *p);
extern char *side_getSlot1ActorById(int a);

/* FUN_00186220 0x186220, 560 bytes */
void FUN_00186220(void *arg0)
{
    char *p;
    unsigned char notDone;
    char *s2;
    char *s3;
    unsigned short st;
    short r;
    int f;

    notDone = 1;
    p = *(char **)((char *)arg0 + 0x10);
    s2 = *(char **)((char *)side_getMemberTask(*(int *)(p + 0xdc)) + 0x10);
    s3 = side_getSlot1ActorById(*(int *)(s2 + 0xdc));
    p = *(char **)(*(char **)((char *)&g_sides[0].w64[0] + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248) + 0x10);
    actor_runPreUpdate(s2);
    st = *(unsigned short *)(s2 + 0xec);
    if (st == 0x51) {
        *(char *)(s2 + 0xf6) = 8;
    } else if (st == 0x9f || (*(int *)(s2 + 0x498) & 0x10000000)) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(short *)(s2 + 0xf0) = 0;
            actor_startPartnerAnim(s2);
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            *(int *)(s2 + 0x498) &= 0xefffffff;
            notDone = 0;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else if (st == 0) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else if (st == 5) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else {
        f = *(int *)(s2 + 0x494);
        if (f & 1) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else if (f & 0x200) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        }
    }
    if (notDone) {
        r = actor_runPartnerChecks(s2);
        if (r != -1) {
            *(short *)(s2 + 0xf0) = r;
            actor_startPartnerAnim(s2);
        }
    }
    actor_updateFlagHandlers(s2);
}
