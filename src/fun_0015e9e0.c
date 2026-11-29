#include "symbols.h"
void FUN_0015e5d0(int);

extern unsigned char g_9bda50;

/* FUN_0015e9e0 0x15E9E0, 192 bytes */
void FUN_0015e9e0(void)
{
    int i;

    switch (g_9bda50) {
    case 0:
        FUN_0015e5d0(0);
        break;
    case 1:
        FUN_0015e5d0(1);
        break;
    case 2:
    case 3:
    default:
        for (i = 0; i < 4; i++) {
            if (g_sides[i].b0a == 2) {
                FUN_0015e5d0(i);
            }
        }
        break;
    }
}
