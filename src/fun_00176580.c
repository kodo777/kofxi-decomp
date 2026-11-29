#include "symbols.h"
extern void FUN_00176690(int);

/* FUN_00176580 0x176580, 80 bytes */
void FUN_00176580(int a)
{
    unsigned char *p = (unsigned char *)((int *)a)[4];
    if (snd_pollBankLoad(p[0xbc], p[0xbd]) != 0) {
        scene_change(FUN_00176690, a);
    }
}
