#include "symbols.h"

extern void FUN_00156a90(int a, int b);

/* FUN_00156c10 0x156C10, 48 bytes */
int FUN_00156c10(char *a, char *b)
{
    FUN_00156a90(*(int *)(b + 0xdc), *a);
    return 2;
}
