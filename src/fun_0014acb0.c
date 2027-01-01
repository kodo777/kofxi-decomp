#include "symbols.h"

extern int FUN_001b0348();
extern int FUN_001b1048();
extern void FUN_001b0a60();
extern int g_415d08;

/* snd_startAfsRead 0x14ACB0, 112 bytes */
/* desc: Opens an AFS file by id and starts an asynchronous read of it into the given buffer. */
void snd_startAfsRead(unsigned short a, void *b)
{
    int s;

    g_415d08 = FUN_001b0348(0, a);
    s = FUN_001b1048(g_415d08) << 11;
    FUN_001b0a60(g_415d08, s / 2048, b);
}
