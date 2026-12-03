#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);

/* net_authErrorConfirmLoop 0x312790, 144 bytes */
/* desc: Waits for confirm on the authentication error screen, then leaves or shows a Yes/No prompt. */
void net_authErrorConfirmLoop(void)
{
    if (FUN_001a3420(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (net_isLinkLost() != 0) {
            FUN_002099d0(net_linkLostErrorInit);
        } else {
            net_loadDnasMessageData(2);
            g_1de4378 = 1;
            task_setOrCreate(func_00312370, 1);
            FUN_002099d0(net_authRetryPromptLoop);
        }
    }
}
