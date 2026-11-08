#include "symbols.h"

int FUN_00323b40(int a, int b);
void FUN_00311090(int a);
void FUN_00193970(void);
void FUN_003054d0();

/* FUN_001917c0 0x1917C0, 256 bytes */
void FUN_001917c0(void *arg0)
{
    unsigned char *p = *(unsigned char **)((char *)arg0 + 16);

    switch (p[1]) {
    case 0:
        FUN_00323890(0, 1, 2);
        p[1] = 1;
    case 1:
        if (FUN_00323b40(0, 2) == 0) {
            return;
        }
        p[1] = 0x30;
    case 0x30:
        if (g_sceneId == 0x102) {
            FUN_00193970();
        }
        g_1d4d918 |= 4;
        FUN_00311090(0);
        FUN_00155ca0(arg0);
        if (g_gameMode == 8) {
            g_9e95c8 = 0;
            if (g_1d11d40 == 0) {
                FUN_003054d0();
            }
        }
        break;
    }
}
