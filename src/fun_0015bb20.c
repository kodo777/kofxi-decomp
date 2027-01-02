#define stage_setEnabled stage_setEnabled_h
#include "symbols.h"
#undef stage_setEnabled
#include "actor.h"
#include "sidework.h"
extern unsigned char g_9b4070[];
extern unsigned char g_9b4078[];
extern void stage_setEnabled();   /* K&R-style: 0x15C030 passes it four arguments */
extern int g_9b407c[];

/* FUN_0015bb20 0x15BB20, 272 bytes */
int FUN_0015bb20(int unused, Task *t)
{
    Actor *p = (Actor *)t->work;

    if (g_sideWork[(p->id & 0xc) >> 2].i08 != 0) {
        ((Actor *)((Task *)g_sideWork[(p->id & 0xc) >> 2].i08)->work)->releaseFlags |= 0x8000;
        stage_setEnabled(1);
        side_setActorsFlag100(1);
        g_9b4070[(p->id & 0xc) >> 2] = 0;
        g_9b4078[((p->id & 0xc) >> 2) * 0x24] = 0;
        *(int *)((char *)g_9b407c + ((p->id & 0xc) >> 2) * 0x24) = 0;
        g_sideWork[(p->id & 0xc) >> 2].i08 = 0;
    }
    return 0;
}
