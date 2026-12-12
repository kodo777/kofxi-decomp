#include "symbols.h"

/* FUN_00209f40 0x209F40, 64 bytes */
extern int pad_readButtons(int, int, int);
extern void FUN_002099d0(void (*fn)(void));

void FUN_00209f40(void)
{
    if (pad_readButtons(3, 0, 0x2000) != 0) {
        FUN_002099d0(FUN_00209f80);
    }
}
