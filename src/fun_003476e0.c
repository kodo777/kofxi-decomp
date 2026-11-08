#include "symbols.h"

extern void FUN_0020da70(int, int, int, int, int, int);

/* FUN_003476e0 0x3476E0, 240 bytes */
void FUN_003476e0(int a0)
{
    int i, j, t;

    t = g_3d4c58[a0];

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 208, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 400, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
}
