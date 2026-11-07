#include "symbols.h"

extern int g_1dcf058;
extern unsigned char g_1dcf060;
extern void FUN_00322b60(void);
extern int FUN_00323b40(int a, int b);

/* FUN_003290f0 0x3290F0, 176 bytes */
void FUN_003290f0(void)
{
    switch (g_1dcf058) {
    case 0:
        gfx_setFadeColors(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        FUN_00322b60();
        FUN_00323890(0, 1, 0);
        g_1dcf058 = 1;
        break;
    case 1:
        if (FUN_00323b40(0, 0) != 0) {
            g_1dcf058 = 48;
        }
        break;
    case 48:
        g_1dcf060 = 1;
        break;
    }
}
