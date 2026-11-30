#include "symbols.h"
extern void FUN_002fda30(void);
extern void FUN_002fda50(void);
extern void FUN_002fdb40(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);

/* net_kddiShowMessageConfirm 0x3008E0, 128 bytes */
/* desc: Loads a message, stores the follow-up callback and shows it until confirmed, for the KDDI file flow. */
void net_kddiShowMessageConfirm(int a, void (*cb)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (cb == 0) {
        g_1dfbe80 = FUN_002fda30;
    } else if ((int)cb == 1) {
        g_1dfbe80 = FUN_002fda50;
    } else {
        g_1dfbe80 = cb;
    }
    FUN_002099d0(FUN_002fdb40);
}
