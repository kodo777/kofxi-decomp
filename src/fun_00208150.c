#include "symbols.h"

/* FUN_00208150 0x208150, 64 bytes */
typedef struct {
    char pad0[0x14];
    int f14;
    int f18;
    char pad1c[0x4F1 - 0x1C];
    unsigned char f4F1;
    char pad4f2[4];
    unsigned char f4F6;
} S208150;

extern S208150 *g_1c09bf8; /* 0x1C09BF8 */

void FUN_00208150(void)
{
    g_1c09bf8->f14 = 0;
    if (g_1c09bf8->f18 == 0) {
        g_1c09bf8->f4F1 = 1;
    }
    g_1c09bf8->f4F6 = 6;
}
