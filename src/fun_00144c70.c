#include "symbols.h"
extern int FUN_00142040(char *a);

extern int *FUN_00142270(char *a);
extern void callQueueB_flush(char *a);
extern void callQueueA_flush(char *a);
extern void FUN_0015ef80(char *a, int b);
extern void FUN_001614a0(char *a, char *b, int c);
extern void FUN_00161a40(char *a);
extern void FUN_00173920(char *a);
extern void FUN_00186e10(char *a);
extern void FUN_00193de0(char *a);
extern void FUN_001897f0(char *a);
extern void FUN_00189a50(char *a);

/* FUN_00144c70 0x144c70, 416 bytes */
int FUN_00144c70(void *unused, Actor *p, int b)
{
    if (p->id & 0x1402800) {
        if (*(int *)((char *)FUN_00142270(((char *)p)) + 0x494) & 0x8000000) {
            p->flags270 |= 0x18000;
        } else {
            p->flags270 &= 0xfffe7fff;
        }
    }
    FUN_0015ef80(((char *)p), b);
    {
        short dy = p->s002 - p->s436;
        p->s430 += (short)(p->s000 - p->s434);
        p->s432 += dy;
    }
    FUN_001614a0(((char *)p), ((char *)p) + 0x268, p->b8c);
    FUN_00161a40(((char *)p) + 0x5f8);
    if (p->id & 0x1e03c00) {
        p->h43a = FUN_00142040(((char *)p));
    } else {
        p->h43a = 0;
    }
    p->h42e &= 0xfff;
    if (p->h43a & ~p->h42e & 0xffff) {
        return p->h0f2 != 0xffff ? 0 : 0x20;
    }
    FUN_00142040(((char *)p));
    callQueueB_flush(((char *)p));
    callQueueA_flush(((char *)p));
    FUN_00173920(((char *)p));
    FUN_00186e10(((char *)p));
    FUN_00193de0(((char *)p));
    FUN_001897f0(((char *)p));
    FUN_00189a50(((char *)p));
    return 0;
}
