#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdd00(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);

/* fun_002fe150 0x2FE150, 96 bytes */
/* desc: Loads memory card message data, stores the completion callback (or the default) and switches to the message state. */
void menu_showMcMessage(int a, void (*cb)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (cb != 0) {
        g_1dfbe80 = cb;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    FUN_002099d0(FUN_002fdd00);
}
