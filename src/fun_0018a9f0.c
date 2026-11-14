#include "symbols.h"
#include "scene.h"

extern int FUN_0018a630(int, int);

/* FUN_0018a9f0 0x18A9F0, 352 bytes */
int FUN_0018a9f0(char *a0, int a1)
{
    int idx;

    if (g_settings.playStyle != 0) {
        return 0xFF;
    }
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        return 0xFF;
    }
    idx = ((unsigned)(*(int *)(a0 + 0xDC) & 0xC) >> 2) & 0xFF;
    if (*(int *)(a0 + 0x49C) & 0x2000000) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x49C) & 0x20000000) {
        return 0xFF;
    }
    if (g_1d4d918 & 0x10100) {
        return 0xFF;
    }
    if (*(unsigned char *)(a0 + 0x4F0) & 0xC0) {
        return 0xFF;
    }
    if ((*((unsigned char *)&g_sides[0].b05 + (unsigned char)idx * 0x248)) == 1) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x490) & 0x2000) {
        return 0xFF;
    }
    if (*(int *)(a0 + 0x48C) & 0x76000) {
        return 0xFF;
    }
    if (*(unsigned char *)(a0 + 0x287) & 8) {
        return FUN_0018a630(idx, a1);
    }
    return 0xFF;
}
