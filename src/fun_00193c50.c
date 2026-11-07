#include "symbols.h"

extern signed char g_9bcf28;
void FUN_00322b60(void);
void FUN_003236d0(void);
int FUN_00323b40(int a, int b);

/* FUN_00193c50 0x193C50, 192 bytes */
void FUN_00193c50(void)
{
    switch (g_9bcf28) {
    case 0:
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        FUN_00322b60();
        FUN_00323890(0, 1, 0);
        g_9bcf28 = 1;
        break;
    case 1:
        if (FUN_00323b40(0, 0) != 0) {
            gfx_setFadeColors(0, 0, 0);
            FUN_003236d0();
            g_9bcf28 = 0x30;
    case 0x30:
            g_9bcf20 = 1;
        }
        break;
    }
}
