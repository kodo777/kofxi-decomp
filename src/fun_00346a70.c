#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void FUN_00347280(void);

/* desc: Yes/no prompt after an error teardown that restarts the server connection or asks whether to quit. */
void net_reconnectPromptLoop(void) {
    unsigned int s = pad_readButtons(3, 0, 0);
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            FUN_002099d0(FUN_00347280);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(net_reconnectQuitConfirmInit);
        }
    }
}
