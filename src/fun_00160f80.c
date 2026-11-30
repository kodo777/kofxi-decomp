#include "symbols.h"

/* actor_runParamLoader 0x160F80, 80 bytes */
/* desc: Packs two shorts and calls the parameter loader selected by the low four bits of the index from the g_361da0 table. */
int actor_runParamLoader(int a, unsigned short idx, short x, short y, int e)
{
    short buf[2];
    buf[0] = x;
    buf[1] = y;
    g_361da0[idx & 0xf](buf, e, a);
    return -1;
}
