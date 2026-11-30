#include "symbols.h"

extern int g_9ba790;
extern void *g_9ba7d8;
extern short g_3637e8;
extern short g_3637d8;
extern short g_3637e0;
extern unsigned char g_9bad80[];
extern unsigned char g_9bacf0[];
extern unsigned char g_9bac60[];
extern unsigned char g_9babe0[];
extern unsigned char g_9baf70[];
extern int g_9ba380[];
extern void *time_msToTicks(int n);

/* result_initLoadTables 0x176CB0, 240 bytes */
/* desc: Resets the demo load cursors and clears the per-resource state arrays. */
void result_initLoadTables(void)
{
    g_9ba790 = 0;
    g_9ba7d8 = time_msToTicks(0x3390);
    g_3637e8 = -1;
    g_3637d8 = -1;
    g_9baf68 = 0;
    g_9ba798 = 0;
    g_9ba7a0 = 0;
    mem_setBytes(g_9bad80, 0, 0x80);
    mem_setBytes(g_9bacf0, 0, 0x80);
    mem_setBytes(g_9bac60, 0, 0x80);
    mem_setBytes(g_9babe0, 0, 0x80);
    mem_setBytes(g_9baf70, 0, 0x600);
    mem_setWords(g_9ba580, 0, 0x80);
    mem_setWords(g_9ba380, 0, 0x80);
    g_3637e0 = -1;
}
