#include "symbols.h"
#include "scene.h"

extern void actor_resetContactState(void *p);
extern int aft_requestStop(int);
extern void actor_clearSlot3B0(void *p, int idx);
extern unsigned short side_getH12(int a);
extern void side_setH12(int a, unsigned short v);
extern char g_9b4070[];
extern unsigned char g_9b4078[];
extern int g_9b407c[];

/* actor_resetMoveState 0x17EA30, 544 bytes */
/* desc: Clears an actor's contact, afterimage, side flag and effect state before a new action. */
void actor_resetMoveState(char *p)
{
    int idx;
    unsigned short t;
    char *a;
    unsigned char *v;

    actor_resetContactState(p);
    *(unsigned char *)(p + 0x8c) &= 0x3f;
    aft_requestStop(*(int *)(p + 0xdc));
    pad_clearSlotFlags((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    stage_setSideFlag((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 0);
    if (!(*(unsigned *)(p + 0x494) & 1)) {
        actor_clearSlot3B0(p, 0);
        actor_clearSlot3B0(p, 1);
    }
    t = side_getH12(*(int *)(p + 0xdc));
    t = t | 0x10;
    side_setH12(*(int *)(p + 0xdc), t & 0xdfdf);
    idx = (*(unsigned *)(p + 0xdc) & 0xc) >> 2;
    a = &g_9b4070[idx];
    if (*a != 0 || g_9b4078[idx * 0x24] != 0) {
        *a = 0;
        g_9b4078[((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24] = 0;
        *(int *)((char *)g_9b407c + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24) = 0;
        fx_runCommand(0x34, side_getMemberTask(*(unsigned *)(p + 0xdc)), 0, 0);
    }
    v = (unsigned char *)side_getSlot1Actor((*(unsigned *)(p + 0xdc) & 0xc) >> 2);
    if (v != 0) {
        v[0x16] &= 0xfc;
    }
    ((unsigned char *)((char *)&g_sides[0].member[0].m18 + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248))[((*(unsigned *)(p + 0xdc) & 0x30) >> 4) * 0x20] = 0;
    ((unsigned char *)((char *)&g_sides[0].member[0].m19 + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248))[((*(unsigned *)(p + 0xdc) & 0x30) >> 4) * 0x20] = 0;
    *(short *)(p + 0x39a) = 0;
    *(short *)(p + 0x39c) = 0;
}
