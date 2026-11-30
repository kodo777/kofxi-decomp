#include "symbols.h"

extern SceneFn g_1ddead8;
extern char s_405180[];
extern void FUN_0010f948(char *s);
extern void FUN_002099d0(SceneFn fn);

/* net_errorStartTask 0x346C20, 64 bytes */
/* desc: Starts the net error state from g_92f78c and passes the NET_ERROR_START_TASK name string. */
void net_errorStartTask(void)
{
    g_1ddead8 = g_92f78c;
    FUN_0010f948(s_405180);
    FUN_002099d0(g_1ddead8);
}
