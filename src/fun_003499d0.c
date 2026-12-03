#include "symbols.h"

extern int g_1dfbe88;
extern void net_startScreenEnter(void (*fn)(void));
extern void net_listEditLoop(void);

/* net_listEditInit 0x3499D0, 96 bytes */
/* desc: Creates the list edit draw task (by list kind) and installs net_listEditLoop. */
void net_listEditInit(void)
{
    if (g_1dfbe88 == 1) {
        task_setOrCreate(func_003493B0, 1);
    } else {
        task_setOrCreate(net_nameListDrawSecond, 1);
    }
    net_startScreenEnter(net_listEditLoop);
}
