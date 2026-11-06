#include "symbols.h"

extern void FUN_0015f0a0(char *p, int v);
extern void FUN_0015ef80(char *p, int v);
extern void FUN_001614a0(char *p, char *q, int v);
extern void FUN_00161a40(char *p);
extern void callQueueB_flush(char *p);
extern void callQueueA_flush(char *p);

/* fun_0017e790 0x17E790, 112 bytes */
void FUN_0017e790(char *p, int v)
{
    FUN_0015f0a0(p, v);
    FUN_0015ef80(p, v);
    FUN_001614a0(p, p + 0x268, *(unsigned char *)(p + 0x8c));
    FUN_00161a40(p + 0x5f8);
    callQueueB_flush(p);
    callQueueA_flush(p);
}
