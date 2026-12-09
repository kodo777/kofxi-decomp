/* NON-MATCHING best attempt: best 98.7%: 96.8->98.7 by loading 0x482 into an int temp before the FUN_00141ca0 call and dropping volatile on its dc arg (non-volatile *(int*)(p+0xdc)). Left: join block order target lhu a2 482 / lw a1 dc / jal / lhu a0 ea, ours a0 ea / a1 dc / jal / a2 482 (temp declaration order c,b,e vs e,b,c and volatile ea did not change it); t+4 base still folded to lhu 6; extra nop after b at 0x141f0c; clamp daddiu vs addiu s0,31. opt_propagation off: 86.8% (worse, extra saved regs) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define bullet_stepAndDraw FUN_00144c70_shared_h
#define actor_checkFlagBranches FUN_00149df0_shared_h
#define bullet_applyFlagBranches FUN_0014a6e0_shared_h
#define bullet_deleteObjectTask FUN_00164a20_shared_h
#include "symbols.h"
#undef bullet_stepAndDraw
#undef actor_checkFlagBranches
#undef bullet_applyFlagBranches
#undef bullet_deleteObjectTask

extern void actor_updateTurnFlag(char *);
extern int actor_checkFlagBranches(char *);
extern void bullet_startPendingAnim(char *);
extern void bullet_placeAtOwner(char *, int);
extern void actor_updateAnimFreeze(char *, char *);
extern void bullet_stepAndDraw(int, char *, char *);
extern void bullet_applyFlagBranches(char *);
extern unsigned short *actor_getAnimScript(int, int, int);
extern unsigned short *FUN_00141ca0(int, int, int);
extern void FUN_001a0560(void);
extern void bullet_deleteObjectTask(char *, int);
extern void fx_deleteTask(char *, int);
extern char *actor_getOwnerActor(char *);
extern int (*g_opTable[])(unsigned short *, char *, char *);

typedef struct { unsigned short a, b; } Entry141;
static inline unsigned short entry_b(unsigned short *e, unsigned int k)
{
    return ((Entry141 *)e)[k].b;
}

/* FUN_00141cf0 0x141CF0, 848 bytes */
void FUN_00141cf0(char *a)
{
    char *p = *(char **)(a + 0x10);
    unsigned short *s;
    unsigned short op;
    unsigned short n;
    int r;
    int i;
    int f;

    if (*(unsigned int *)(p + 0xdc) & 0x1803000) {
        actor_updateTurnFlag(p);
        r = actor_checkFlagBranches(p);
        if ((short)r != -1) {
            *(short *)(p + 0xf0) = r;
            bullet_startPendingAnim(p);
        } else if (*(unsigned short *)(p + 0xf2) != 0xffff) {
            *(unsigned short *)(p + 0xf0) = *(unsigned short *)(p + 0xf2);
            *(unsigned short *)(p + 0xf2) = 0xffff;
            bullet_startPendingAnim(p);
        }
    }
    if (*(unsigned int *)(p + 0xdc) & 0x1e03c00) {
        if (*(short *)(a + 0x20) == 0) {
            bullet_placeAtOwner(p, *(int *)(p + 0x5f4));
        }
    }
    actor_updateAnimFreeze(p, a);
    *(unsigned char *)(p + 0x438) &= 0x1f;
    if (*(unsigned int *)(p + 0x270) & 0x49200) {
        bullet_stepAndDraw(0, p, a);
        goto tail;
    }
    if ((*(unsigned int *)(p + 0x494) & 0x8000000) && !(*(unsigned int *)(p + 0x498) & 0x20)) {
        bullet_stepAndDraw(0, p, a);
        goto tail;
    }
    *(unsigned char *)(p + 0x438) |= 0x20;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    bullet_applyFlagBranches(p);
    if (*(unsigned char *)(p + 0x438) & 1) {
        unsigned short *t = actor_getAnimScript(*(volatile int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7));
        unsigned int k = *(unsigned short *)(p + 0xec);
        if (k < (unsigned int)t[0]) {
            *(unsigned short *)(p + 0x482) = entry_b(t + 2, k);
        }
        {
            int c = *(unsigned short *)(p + 0x482);
            t = FUN_00141ca0(*(volatile unsigned short *)(p + 0xea), *(int *)(p + 0xdc), c);
        }
        *(unsigned short **)(p + 0x3f8) = t;
        *(unsigned short **)(p + 0x3fc) = t;
        *(unsigned char *)(p + 0x438) &= 0xfe;
        *(unsigned short *)(p + 0x404) = 0;
    }
    i = 0;
    *(unsigned short *)(p + 0x400) += 1;
    *(int *)(p + 0x410) = 0;
    *(short *)(p + 0x46c) = 0;
    *(int *)(p + 0x470) = 0;
    *(int *)(p + 0x474) = 0;
    s = *(unsigned short **)(p + 0x3f8);
    for (;;) {
        op = *s;
        s++;
        if (op == 0xffff) {
            break;
        }
        if ((op & 0xf000) == 0xa000) {
            op &= 0xfff;
        } else {
            FUN_001a0560();
        }
        r = g_opTable[op](s, p, a);
        n = r & 0xf;
        f = r & 0xf0;
        s += n;
        if (f == 0x20) {
            if (*(unsigned int *)(p + 0xdc) & 0x600c00) {
                bullet_deleteObjectTask(a, n * 2);
            } else if (*(unsigned int *)(p + 0xdc) & 0x1803000) {
                fx_deleteTask(a, n * 2);
            }
            return;
        }
        if (f == 0x10) {
            break;
        }
        i = (i + 1) & 0xffff;
        if (i >= 0x20) {
            i = 0x1f;
        }
    }
    *(unsigned short *)(p + 0x404) += 1;
tail:
    if (*(unsigned int *)(p + 0xdc) & 0x300) {
        *(unsigned char *)(p + 0x3e9) = 0;
        return;
    }
    if (*(unsigned int *)(p + 0xdc) & 0x608c00) {
        char *q = actor_getOwnerActor(p);
        *(unsigned char *)(q + 0x3e9) |= *(unsigned char *)(p + 0x3e9);
    }
}
