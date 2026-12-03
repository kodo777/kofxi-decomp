#include "symbols.h"
extern void net_startScreenEnter(void *);
extern char net_stageDrawTask[];
extern char net_nameEntryDraw[];
extern char FUN_00347aa0[];
extern unsigned short g_1dfbe92;
extern unsigned short g_1dfbe94;
extern char *g_3d4060;

/* desc: Creates the text entry draw task, clears the cursor state and input buffer and enters the screen. */
void net_nameEntryInit(void)
{
    task_setOrCreate(net_stageDrawTask, 0);
    task_setOrCreate(net_nameEntryDraw, 1);
    g_1dfbe90 = 0;
    g_1dfbe92 = 0;
    g_1dfbe94 = 0;
    FUN_001272d8(g_3d4060 + 0x220, 0xFF, 0x20);
    net_startScreenEnter(FUN_00347aa0);
}
