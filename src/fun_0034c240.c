#include "symbols.h"
extern short g_1dfbe92, g_1dfbe98, g_1dfbe9a; /* 0x1DFBE92, 0x1DFBE98, 0x1DFBE9A */
extern void FUN_0034c2c0(void);
extern void net_startScreenEnter(void (*)(void));

/* FUN_0034c240 0x34C240, 128 bytes */
void FUN_0034c240(void)
{
    unsigned short wide = g_1dfbe90;

    g_1dfbe92 = 0;
    if (wide == 0) {
        task_setOrCreate(net_drawEntryTable, 1);
    } else {
        task_setOrCreate(net_drawEntryTableWide, 1);
    }
    clearBuf_1de4380();
    g_1dfbe98 = wide;
    g_1dfbe9a = 0;
    net_startScreenEnter(FUN_0034c2c0);
}
