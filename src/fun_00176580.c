#include "symbols.h"
extern void result_messLoop(int);

/* result_loadWaitBankLoad 0x176580, 80 bytes */
/* desc: waits until snd_pollBankLoad succeeds */
void result_loadWaitBankLoad(int a)
{
    unsigned char *p = (unsigned char *)((int *)a)[4];
    if (snd_pollBankLoad(p[0xbc], p[0xbd]) != 0) {
        scene_change(result_messLoop, a);
    }
}
