#include "symbols.h"

/* FUN_002081d0 0x2081D0, 80 bytes */
typedef struct {
    char pad0[0x14];
    int f14;
    int f18;
    int f1C;
    char pad20[0x4F1 - 0x20];
    unsigned char f4F1;
    char pad4f2[5];
    unsigned char f4F7;
} S2081D0;

extern S2081D0 *g_1c09bf8; /* 0x1C09BF8 */

void FUN_002081d0(void)
{
    g_1c09bf8->f1C = 0;
    g_1c09bf8->f18 = 0;
    g_1c09bf8->f4F7 = 9;
    if (g_1c09bf8->f14 == 0) {
        g_1c09bf8->f4F1 = 1;
    }
}
