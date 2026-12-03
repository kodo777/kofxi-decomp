#include "symbols.h"
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* desc: Opens the reconnect Yes/No prompt, or the link-lost error if the link is down. */
void net_reconnectPromptInit(void)
{
    if (net_isLinkLost() != 0) {
        FUN_002099d0(net_linkLostErrorInit);
    } else {
        net_loadMessageFile(0x20);
        task_setOrCreate(D_344000, 1);
        g_1de4378 = 0;
        FUN_002099d0(net_reconnectPromptLoop);
    }
}
