#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_setPendingScene(int, SceneFn);
extern void FUN_002099d0(void (*)(void));
extern void net_listNameConfirmInit(void);
extern void net_listSelectRestoreCursor(int);
extern void net_nameEntryInit(void);
extern int g_1dfbe80;
extern unsigned short g_1dfbe96;

/* fun_00349ef0 0x349EF0, 112 bytes */
/* desc: Waits for confirm on the duplicate name message, then reopens name entry. */
void net_listDuplicateConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        net_setPendingScene((int)net_listNameConfirmInit, net_listSelectRestoreCursor);
        g_1dfbe80 = g_1dfbe96;
        FUN_002099d0(net_nameEntryInit);
    }
}
