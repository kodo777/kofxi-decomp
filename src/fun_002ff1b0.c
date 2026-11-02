#include "symbols.h"

extern int FUN_002fe460(void);
extern void FUN_002fe060(int a, int b);
extern void FUN_002fe0d0(int a, int b);

/* FUN_002ff1b0 0x2FF1B0, 64 bytes */
void FUN_002ff1b0(void)
{
    if (FUN_002fe460() != 0) {
        FUN_002fe060(8, 0);
    } else {
        FUN_002fe0d0(11, 0);
    }
}
