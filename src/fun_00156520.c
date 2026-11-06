#include "symbols.h"

extern void FUN_0015f0a0(char *p, int v);
extern void FUN_0015ef80(char *p, int v);
extern void FUN_001614a0(char *p, char *q, int v);
extern void FUN_00161a40(short *p);
extern void callQueueB_flush(char *p);
extern void callQueueA_flush(char *p);

/* fun_00156520 0x156520, 112 bytes */
int FUN_00156520(int unused, char *p, int v)
{
    FUN_0015f0a0(p, v);
    FUN_0015ef80(p, v);
    FUN_001614a0(p, p + 0x268, *(unsigned char *)(p + 0x8C));
    FUN_00161a40((short *)(p + 0x5F8));
    callQueueB_flush(p);
    callQueueA_flush(p);
    return 0x80;
}
