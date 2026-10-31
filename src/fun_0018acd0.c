#include "symbols.h"

/* FUN_0018acd0 0x18ACD0, 112 bytes */
unsigned char FUN_0018acd0(char *a)
{
    if (g_1d4d918 & 0x10100) {
        return 0;
    }
    if (*(int *)(a + 0x490) & 0x2000) {
        return 0;
    }
    if (*(int *)(a + 0x48C) & 0x76000) {
        return 0;
    }
    return ((*(int *)(a + 0x4A0) & 0x1F) != 0) ^ 1;
}
