#define stage_setEnabled stage_setEnabled_h
#define FUN_0019f2a0 FUN_0019f2a0_h
#include "symbols.h"
#undef stage_setEnabled
#undef FUN_0019f2a0

extern unsigned char g_9b4078[];
extern int g_9b407c[];
extern char g_35ec38[];
extern void stage_setEnabled();   /* K&R-style: 0x15C030 passes it four arguments */
extern void FUN_0019f2a0();   /* K&R-style: 0x15C030 passes it one argument */
extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);

/* FUN_0015c030 0x15C030, 320 bytes */
Task *FUN_0015c030(int unused, Task *t, short *arg)
{
    Actor *p = (Actor *)t->work;
    short s = *arg;
    Task *n = fx_createEffectTask(t, 0, fx_scriptSimpleTask, 0, 0, 0);
    Actor *q;
    unsigned char old;
    unsigned int idx;

    if (n != 0) {
        q = (Actor *)n->work;
        q->id = p->id & 0x3f;
        q->id = q->id | 0x1000;
        q->fxScriptPtr = (unsigned char *)g_35ec38;
        g_9b4078[((q->id & 0xc) >> 2) * 0x24] = 2;
        old = g_9bd9c8;
        idx = (q->id & 0xc) >> 2;
        g_9bd9c8 = old | g_9b4078[idx * 0x24];
        stage_setEnabled(1, old, idx, g_9b4078);
        FUN_0019f2a0(-1);
        *(int *)((char *)g_9b407c + ((q->id & 0xc) >> 2) * 0x24) = 0x3f800000;
        q->effectTimer = s;
        q->jumpAnimId = 0xffff;
        q->releaseFlags = 0;
    }
    return n;
}
