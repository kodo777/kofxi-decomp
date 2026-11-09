#include "symbols.h"

extern unsigned char g_9bdb55[]; /* 0x9BDB55, stride 0x248 */
extern int FUN_0018a630(int, int);

/* FUN_0018a7a0 0x18A7A0, 288 bytes */
int FUN_0018a7a0(char *a0, int a1)
{
    int idx;

    if (g_92f35a != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    idx = ((unsigned)(*(int *)(a0 + 0xDC) & 0xC) >> 2) & 0xFF;
    if (*(int *)(a0 + 0x49C) & 0x400000) {
        return 0xFF;
    }
    if (g_1d4d918 & 0x10100) {
        return 0xFF;
    }
    if (g_9bdb55[(unsigned char)idx * 0x248] == 1) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x490) & 0x2000) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x48C) & 0x76000) {
        return 0xFF;
    }
    return FUN_0018a630(idx, a1);
}
