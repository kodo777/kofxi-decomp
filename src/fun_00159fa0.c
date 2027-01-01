#include "symbols.h"

extern char g_35e9c0[];
extern char g_35e9c8[];
extern char g_35e9d0[];
extern char g_35e9d8[];
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern int side_getOpponentPointTask(unsigned int);
extern void fx_runCommand(int, int, int, int);

/* FUN_00159fa0 0x159FA0, 432 bytes */
Task *FUN_00159fa0(int kind, Task *t, short *arg)
{
    Actor *p = (Actor *)t->work;
    short s = *arg;
    Task *n = fx_createEffectTask(t, 0, fx_scriptSimpleTask, 0, 0, 0);
    Actor *q;

    if (n != 0) {
        q = (Actor *)n->work;
        q->id = p->id & 0x3f;
        q->id = q->id | 0x10000;
        switch ((unsigned char)kind) {
        case 0x33:
            q->fxScriptPtr = (unsigned char *)g_35e9c0;
            fx_setScreenColor(0);
            break;
        case 0x34:
            q->fxScriptPtr = (unsigned char *)g_35e9c8;
            goto tail;
        case 0x35:
            q->fxScriptPtr = (unsigned char *)g_35e9d0;
            goto tail;
        case 0x36:
            {
                Actor *r = (Actor *)t->work;
                int o;
                short h;
                q->fxScriptPtr = (unsigned char *)g_35e9d0;
                o = side_getOpponentPointTask(r->id);
                h = s / 2;
                fx_runCommand(0x35, o, h, 0);
            }
            break;
        case 0x37:
            q->fxScriptPtr = (unsigned char *)g_35e9d8;
            goto tail;
        default:
            q->fxScriptPtr = (unsigned char *)g_35e9c8;
        tail:
            break;
        }
        q->jumpAnimId = 0xffff;
        q->releaseFlags = 0;
        q->effectTimer = s / 2;
    }
    return n;
}
