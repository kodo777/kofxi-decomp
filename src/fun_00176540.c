#include "symbols.h"

/* result_loadStartBankLoad 0x176540, 64 bytes */
/* desc: starts polling the sound bank load then advances */
void result_loadStartBankLoad(int *a)
{
    unsigned char *p = (unsigned char *)a[4];
    snd_pollBankLoad(p[0xbc], p[0xbd]);
    scene_change(result_loadWaitBankLoad, (int)a);
}
