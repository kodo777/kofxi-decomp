#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);

/* net_searchResultConfirmLoop 0x34F620, 80 bytes */
/* desc: Waits for confirm on a search result message, then requests the room list again. */
void net_searchResultConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0((void *)net_requestRoomList);
    }
}
