#include "symbols.h"

extern unsigned char g_9b4078[];
extern int g_9b407c[];
extern char g_35ec30[];
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);

/* FUN_0015bf10 0x15BF10, 288 bytes */
Task *FUN_0015bf10(int unused, Task *t)
{
    Actor *p = (Actor *)t->work;
    Task *n = fx_createEffectTask(t, 0, fx_scriptSimpleTask, 0, 0, 0);
    Actor *q;
    unsigned char old;
    unsigned int idx;

    if (n != 0) {
        q = (Actor *)n->work;
        q->id = p->id & 0x3f;
        q->id = q->id | 0x1000;
        q->fxScriptPtr = (unsigned char *)g_35ec30;
        g_9b4078[((q->id & 0xc) >> 2) * 0x24] = 2;
        old = g_9bd9c8;
        idx = (q->id & 0xc) >> 2;
        g_9bd9c8 = old | g_9b4078[idx * 0x24];
        FUN_0019f2a0(0xff000000, old, idx, g_9b4078);
        *(int *)((char *)g_9b407c + ((q->id & 0xc) >> 2) * 0x24) = 0;
        q->effectTimer = 0;
        q->jumpAnimId = 0xffff;
        q->releaseFlags = 0;
    }
    return n;
}
