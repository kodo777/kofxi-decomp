#include "symbols.h"

/* result_taskStartBankLoad 0x176540, 64 bytes */
void result_taskStartBankLoad(int *a)
{
    unsigned char *p = (unsigned char *)a[4];
    snd_pollBankLoad(p[0xbc], p[0xbd]);
    scene_change(result_taskWaitBankLoad, (int)a);
}
