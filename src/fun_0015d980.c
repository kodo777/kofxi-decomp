#include "symbols.h"

extern char g_9b4070[];
extern char g_9b4078[];
extern int g_9b407c[];
extern char g_9b4080[];
extern char g_9b4074;

/* FUN_0015d980 0x15D980, 208 bytes */
void FUN_0015d980(char *p)
{
    g_9b4070[(*(unsigned *)(p + 0xdc) & 0xc) >> 2] = 0;
    g_9b4078[((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24] = 0;
    *(int *)((char *)g_9b407c + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24) = 0;
    g_9b4080[((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24] = 0;
    FUN_0015c870(0x34, side_getMemberTask(*(unsigned *)(p + 0xdc)), 0, 0);
    g_9b4074 = 0;
}
