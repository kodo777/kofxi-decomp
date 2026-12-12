#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00221740(int);
extern void FUN_002099d0(void (*)(void));

/* net_connectErrorConfirmLoop 0x3462C0, 208 bytes */
/* desc: Waits for confirm on the connection set-up error message, then continues according to the connection object's status. */
void net_connectErrorConfirmLoop(void)
{
    int r;
    if (pad_readButtons(3, 0, 0x2000)) {
        FUN_0014e3f0(0x126, 0);
        r = FUN_00221a58(g_3d40a8);
        switch (r) {
        case 0:
        case 7:
        case 8:
            net_disconnectExit();
            break;
        case 6:
            net_disconnectStop();
            break;
        default:
            if (!FUN_00221740(g_3d40a8)) {
                net_disconnectStop();
            } else {
                FUN_002099d0(net_disconnectWaitUpLoop);
            }
            break;
        }
    }
}
