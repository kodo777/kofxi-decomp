#include "symbols.h"

extern void FUN_00152c60(void);
extern void FUN_00153470(void);
extern void FUN_00152930(void);

/* FUN_00151a70 0x151A70, 128 bytes */
void FUN_00151a70(void)
{
    if (g_92f348 & 1) {
        if (!(g_92f348 & 2)) {
            FUN_00152c60();
        }
        g_92f348 &= 0xFFFE;
    }
    if (g_92f348 & 8) {
        FUN_00153470();
    }
    FUN_00152930();
}
