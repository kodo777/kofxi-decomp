#include "symbols.h"
extern short g_1dfbe92, g_1dfbe9a; /* 0x1DFBE92, 0x1DFBE9A */
extern void clearBuf_1de4380(void);
extern void net_startScreenEnter(void (*)(void));
extern void FUN_0034c5d0(void), FUN_0034c8c0(void);
void FUN_0034c870(void) {
    g_1dfbe92 = 0;
    task_setOrCreate(FUN_0034c5d0, 1);
    clearBuf_1de4380();
    g_1dfbe9a = 0;
    net_startScreenEnter(FUN_0034c8c0);
}
