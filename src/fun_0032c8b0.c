#include "symbols.h"

/* FUN_0032c8b0 0x32C8B0, 48 bytes */
int FUN_0032c8b0(int idx, int n)
{
    char *p = (char *)(&g_1dcf380)[idx];
    int i = n + 1;
    return (int)p + *(int *)(p + i * 4);
}
