#include "symbols.h"

/* FUN_00194190 0x194190, 96 bytes */
int FUN_00194190(int a0, char *a1)
{
    if (*(unsigned char *)(a1 + 0x354) == 1) {
        return FUN_00194120(a0, a1);
    }
    return 0;
}

int func_001941C0(int a0, char *a1)
{
    return *(unsigned char *)(a1 + 0x354) == 2;
}

int func_001941D0(void)
{
    return 1;
}

int func_001941E0(int a0, char *a1)
{
    return (*(int *)(a1 + 0x494) & 0x18) != 0;
}
