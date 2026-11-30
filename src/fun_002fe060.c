#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdae0(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);

/* fun_002fe060 0x2FE060, 112 bytes */
/* desc: Loads a message, stores the follow-up callback and shows it with a 60-frame wait. */
void menu_showMessageTimed(int a, void (*cb)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (cb != 0) {
        g_1dfbe80 = cb;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    g_1dfbe90 = 60;
    FUN_002099d0(FUN_002fdae0);
}
