#include "symbols.h"

void FUN_0020a3c0(void);
void FUN_0020a400(void);

/* FUN_00209830 0x209830, 64 bytes (tail-call stub + FUN_00209840) */
void FUN_00209830(void)
{
    FUN_0020a3c0();
}

void FUN_00209840(void)
{
    FUN_0020a3c0();
    FUN_0020a400();
}
