#include "symbols.h"

/* FUN_00208190 0x208190, 64 bytes */
typedef struct {
    char pad0[0x18];
    int f18;
    char pad1C[0x4F1 - 0x1C];
    unsigned char f4F1;
} S208190;

extern S208190 *g_1c09bf8; /* 0x1C09BF8 */
extern void FUN_002041d0(int);

void FUN_00208190(void)
{
    FUN_002041d0(1);
    if (g_1c09bf8->f18 != 0) {
        g_1c09bf8->f4F1 = 0;
    }
}
