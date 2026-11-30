#include "symbols.h"
extern void FUN_002fda30(void);
extern void FUN_002fda50(void);
extern void FUN_002fdae0(void);

extern void (*g_1dfbe80)(void);
extern void FUN_002099d0(void *);

/* net_kddiShowMessageTimed 0x3009E0, 128 bytes */
/* desc: Loads a message, stores the follow-up callback and shows it with a 60-frame wait, for the KDDI file flow. */
void net_kddiShowMessageTimed(unsigned short a, void (*cb)(void))
{
    menu_loadMcMessageData(a);
    if (cb == 0) {
        g_1dfbe80 = FUN_002fda30;
    } else if ((int)cb == 1) {
        g_1dfbe80 = FUN_002fda50;
    } else {
        g_1dfbe80 = cb;
    }
    g_1dfbe90 = 60;
    FUN_002099d0(FUN_002fdae0);
}
