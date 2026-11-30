#include "symbols.h"

extern short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);

/* net_authRetryPromptLoop 0x312820, 176 bytes */
/* desc: Yes/No prompt after an authentication error that either restarts authentication or leaves. */
void net_authRetryPromptLoop(void)
{
    int v = FUN_001a3420(3, 0, 0);
    if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = !!g_1de4378 ^ 1;
    } else if (v & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 != 0) {
            FUN_002099d0((void *)FUN_003464b0);
        } else {
            FUN_002099d0((void *)net_authStart);
        }
    }
}
