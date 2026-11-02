#include "symbols.h"

extern char *FUN_0018a040(int idx);
extern void array_setS16(short *arr, int idx, short val);

/* fun_00353ec0 0x353EC0, 96 bytes */
void FUN_00353ec0(void)
{
    char *p;

    p = FUN_0018a040(0);
    *(int *)(p + 1180) |= 0x1ff;
    array_setS16((short *)(p + 652), 0, 40);
    p = FUN_0018a040(1);
    *(int *)(p + 1180) |= 0x1ff;
    array_setS16((short *)(p + 652), 0, 40);
}
