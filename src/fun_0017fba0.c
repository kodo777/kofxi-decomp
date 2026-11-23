#include "symbols.h"

/* FUN_0017fba0 0x17FBA0, 128 bytes */
unsigned char FUN_0017fba0(char *a0, int a1, int a2)
{
    int idx;

    switch (a1) {
    case 0:
        a0 = *(char **)(a0 + 0x518);
        if (*(int *)(a0 + 0xdc) & 0x100000) return 3;
        idx = (unsigned char)a0[0x27f] & 0xf;
        break;
    case 1:
        if (*(int *)(a0 + 0xdc) & 0x100000) return 3;
        idx = (unsigned char)a0[0x27f] & 0xf;
        break;
    }
    return (g_363c60 + idx * 3)[a2];
}
