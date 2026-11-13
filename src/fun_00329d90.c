#include "symbols.h"

extern unsigned char g_92f35f;
extern short g_1dcf2a8;
extern signed char g_1dcf2a0;
extern unsigned char g_9bdb10;
extern void side_resetByMode(int, int);
extern void FUN_00322b60(void);
extern void FUN_0014e340(void);
extern int FUN_00323b40(int a, int b);
extern unsigned short FUN_00171b30(int a, int b);

/* FUN_00329d90 0x329D90, 560 bytes */
void FUN_00329d90(void)
{
    unsigned short pad = 0;
    int mode;

    switch (g_92f35f) {
    case 0:
        mode = 6;
        break;
    case 1:
        mode = 6;
        break;
    case 2:
        mode = 6;
        break;
    default:
        mode = 6;
        break;
    }

    switch (g_1dcf2a8) {
    case 0:
        side_resetByMode(48, g_1dcf2a8);
        gfx_setFadeColors(0xffffff, 0xffffff, 0xffffff);
        FUN_00322b60();
        FUN_00323890(mode, 1, 0);
        FUN_00323890(9, 1, 0);
        g_1dcf2a8 = 1;
        break;
    case 1:
        if (g_9bdb10 & 1) {
            pad |= FUN_00171b30(0, 2);
        }
        if (g_9bdb10 & 2) {
            pad |= FUN_00171b30(1, 2);
        }
        if (g_9bdb10 & 4) {
            pad |= FUN_00171b30(2, 2);
        }
        if (g_9bdb10 & 8) {
            pad |= FUN_00171b30(3, 2);
        }
        if (pad & 0x1f00) {
            g_1dcf2a8 = 32;
        }
        if (FUN_00323b40(mode, 0) == 0) {
            break;
        }
        g_1dcf2a8 = 32;
    case 32:
        FUN_0014e340();
        FUN_00323890(8, 1, 0);
        g_1dcf2a8 = 33;
        break;
    case 33:
        if (FUN_00323b40(8, 0) == 0) {
            break;
        }
        g_1dcf2a8 = 48;
    case 48:
        gfx_setFadeColors(0, 0, 0);
        g_1dcf2a0 = 1;
        break;
    }
}
