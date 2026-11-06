/* NON-MATCHING best attempt: best ~60%: 4 stores via separate lui/addiu per field symbol (g_9b44d4/d8/dc/de char arrays + i=g_callQueueB*12) right, but target reloads g_callQueueB (lbu) after all stores and schedules addr computations first; ours hoists the load/increment. Tried struct array, per-field E4/E2 arrays, volatile g_callQueueB, volatile cast on reload. */
#include "symbols.h"

extern char g_9b44d4[];
extern char g_9b44d8[];
extern char g_9b44dc[];
extern char g_9b44de[];

/* FUN_0015ed90 0x15ED90, 112 bytes */
int FUN_0015ed90(int a, int b, short c, short d)
{
    int i = g_callQueueB * 12;
    *(int *)(g_9b44d4 + i) = a;
    *(int *)(g_9b44d8 + i) = b;
    *(short *)(g_9b44dc + i) = c;
    *(short *)(g_9b44de + i) = d;
    g_callQueueB = *(volatile unsigned char *)&g_callQueueB + 1;
    return 0;
}
