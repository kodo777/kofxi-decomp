#include "symbols.h"

extern void FUN_00156a90(int a, int b);

/* FUN_00156be0 0x156BE0, 48 bytes */
int FUN_00156be0(char *a, char *b)
{
    FUN_00156a90(*(int *)(b + 0xdc), *a);
    return 2;
}
