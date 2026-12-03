#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00209f80 0x209F80, 80 bytes */
void FUN_00209f80(void)
{
    if (net_isLinkLost() != 0) {
        FUN_002099d0(net_linkLostErrorInit);
        return;
    }
    FUN_002099d0(FUN_00209fd0);
}
