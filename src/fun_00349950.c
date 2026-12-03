#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));
extern void net_startScreenEnter(void (*fn)(void));
extern int g_1dfbe88;

/* net_listSelectInit 0x349950 */
/* desc: Resets the cursor and enters the registered name list selection. */
void net_listSelectInit(void)
{
    g_1de4378 = 0;
    FUN_002099d0(FUN_00349970);
}

/* FUN_00349970 0x349970 */
void FUN_00349970(void)
{
    if (g_1dfbe88 == 1) {
        task_setOrCreate(func_003493B0, 1);
    } else {
        task_setOrCreate(net_nameListDrawSecond, 1);
    }
    net_startScreenEnter(net_listSelectLoop);
}
