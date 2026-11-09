#include "symbols.h"

void FUN_0018f420(void *);

/* FUN_0018f2b0 0x18F2B0, 304 bytes */
void FUN_0018f2b0(unsigned short a)
{
    switch (a) {
    case 0:
        FUN_0018f420(&g_9bbc10[2][0]);
        FUN_0018f420(&g_9bbc10[2][1]);
        FUN_0018f420(&g_9bbc10[2][2]);
        FUN_0018f420(&g_9bbc10[2][3]);
        break;
    case 1:
        FUN_0018f420(&g_9bbc10[1][0]);
        FUN_0018f420(&g_9bbc10[1][1]);
        FUN_0018f420(&g_9bbc10[1][2]);
        FUN_0018f420(&g_9bbc10[1][3]);
        break;
    case 2:
        FUN_0018f420(&g_9bbc10[0][0]);
        FUN_0018f420(&g_9bbc10[0][1]);
        FUN_0018f420(&g_9bbc10[0][2]);
        FUN_0018f420(&g_9bbc10[0][3]);
        break;
    case 3:
        FUN_0018f420(&g_9bbc10[0][0]);
        FUN_0018f420(&g_9bbc10[0][1]);
        FUN_0018f420(&g_9bbc10[0][2]);
        FUN_0018f420(&g_9bbc10[0][3]);
        break;
    }
    slots32_release();
}
