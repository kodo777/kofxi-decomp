#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));

/* fun_00347690 0x347690, 80 bytes */
/* desc: Waits for confirm after the server refuses the entry request (reply 0x4221), then requests the server list again. */
void net_serverEntryFailConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0x2000)) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(net_requestServerListFresh);
    }
}
