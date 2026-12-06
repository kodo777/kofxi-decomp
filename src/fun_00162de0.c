#include "symbols.h"

typedef struct {
    char pad0[0x10];
    unsigned char flags;
    char pad11[3];
    unsigned short cnt;
    char pad16[2];
    struct {
        int f18;
        short f1c;
        short f1e;
        unsigned short f20;
        unsigned char f22;
        char pad23;
    } e[1];
} Tbl;

extern Tbl *task_getParentWork(void *a);
extern char *side_getMemberActor(int a);
extern int actor_requestSpriteAnim(unsigned short a, int *b);
extern void actor_stepAnim(char *p, void *a);
extern int actor_runVectorOp(unsigned short idx, short a1, int a2, short a3, void *out);
extern void actor_addToDrawQueue(char *p);
extern void actor_runBoxMaskHandlerBits67(Actor *p);
extern void actor_queueCollision(char *p);
extern void task_destroy(void *a);

/* aft_ghostTrailTask 0x162DE0, 384 bytes */
/* desc: AFT ghost task that replays position and sprite from the 74-entry history ring */
void aft_ghostTrailTask(char *a)
{
    Tbl *t = task_getParentWork(a);
    char *p;
    char *o;
    short i;
    int k;
    if (t->flags & 1) {
        t->cnt--;
        task_destroy(a);
        return;
    }
    p = *(char **)(a + 16);
    o = side_getMemberActor(*(int *)(p + 220));
    *(int *)(p + 624) &= ~0x3000;
    if (!(*(int *)(o + 624) & 0x3000)) {
        i = *(short *)(p + 1544);
        *(short *)p = t->e[i].f1c;
        *(short *)(p + 2) = t->e[i].f1e;
        *(unsigned char *)(p + 140) = t->e[i].f22;
        *(int *)(p + 624) = t->e[i].f18;
        if (*(unsigned short *)(p + 628) != t->e[i].f20)
            actor_requestSpriteAnim(t->e[i].f20, (int *)(p + 616));
        i = i + 1;
        if (i >= 74)
            i = 0;
        *(short *)(p + 1544) = i;
    } else {
        *(int *)(p + 624) |= 0x3000;
    }
    actor_stepAnim(p, a);
    for (k = 0; k < 3; k++)
        actor_runVectorOp(3, 0, 0, 0, p + k * 40 + 692);
    actor_applyCamOffsetX((Actor *)p);
    actor_addToDrawQueue(p);
    actor_runBoxMaskHandlerBits67((Actor *)p);
    if (t->flags & 2)
        actor_queueCollision(p);
}
