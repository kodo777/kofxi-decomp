#include "symbols.h"

extern void FUN_0014bb50(int, int);
extern void FUN_00176580(int);

/* FUN_00176540 0x176540, 64 bytes */
void FUN_00176540(int *a)
{
    unsigned char *p = (unsigned char *)a[4];
    FUN_0014bb50(p[0xbc], p[0xbd]);
    scene_change(FUN_00176580, (int)a);
}
