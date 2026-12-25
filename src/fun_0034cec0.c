#include "symbols.h"

void FUN_0034d390(void);
void FUN_0034cf10(void);
extern void net_startScreenEnter(int);

/* FUN_0034cec0 0x34CEC0, 80 bytes */
void FUN_0034cec0(void)
{
    clearBuf_1de4380();
    task_setOrCreate(FUN_0034d390, 1);
    g_1de4370 = 0;
    g_1de4378 = 0;
    net_startScreenEnter((int)FUN_0034cf10);
}
