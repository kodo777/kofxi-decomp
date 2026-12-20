/* NON-MATCHING best attempt: no new gain: all 24 declaration permutations of s3/p/notDone/s2 and alternate notDone types keep 95.6% (560/560); s1/s3 swap and 0/5 block schedule unchanged. */
/* NON-MATCHING best attempt: best 95.6%: D rule not broken: every bnel/beqzl slot already matches the target (0x9f/0/5 else blocks have one predecessor and take the moved head instr: lw a0 / lui), so what is left is register allocation and scheduling inside a block. notDone gets s3 and the slot ptr gets s1 (target: s1 and s3). 0/5 else blocks: lui as v0, li 8 after and (target: lui v1, li 8 before ori). Tried 2026-12-12: int notDone 95.2% (addiu, not daddiu); mask-first order in the 0/5 blocks 95.6% (no change); local g=0x498 from the condition, used as g&mask in 0/5, 95.6% (same code); f6=8 first with g 9x% (worse, sb moves up); s3 declared first 95.6%; notDone=1 after the p load 95.6%. Permuter candidate (regalloc only) */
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
    char *s3;
    char *p;
    unsigned char notDone;
    char *s2;
    unsigned short st;
    short r;
    int f;
    int g;

    p = *(char **)((char *)arg0 + 0x10);
    notDone = 1;
    s2 = *(char **)((char *)side_getMemberTask(*(int *)(p + 0xdc)) + 0x10);
    s3 = side_getSlot1ActorById(*(int *)(s2 + 0xdc));
    p = *(char **)(*(char **)((char *)&g_sides[0].w64[0] + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248) + 0x10);
    actor_runPreUpdate(s2);
    st = *(unsigned short *)(s2 + 0xec);
    if (st == 0x51) {
        *(char *)(s2 + 0xf6) = 8;
    } else if (st == 0x9f || ((g = *(int *)(s2 + 0x498)) & 0x10000000)) {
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
            *(int *)(s2 + 0x498) = g & 0xefffffff;
            notDone = 0;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else if (st == 5) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            *(int *)(s2 + 0x498) = g & 0xefffffff;
            notDone = 0;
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
