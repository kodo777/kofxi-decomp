#include "symbols.h"

/* result_resetObjTables 0x17AF80, 144 bytes */
/* desc: Clears the object layer table, the script slot map and the related counters. */
void result_resetObjTables(void)
{
    int i;
    for (i = 0; i < 80; i++) {
        g_9bb580[i * 2] = 0;
    }
    for (i = 0; i < 128; i++) {
        g_9bb600[i] = -1;
    }
    g_9bb570 = 0;
    g_9bb578 = 0;
}
