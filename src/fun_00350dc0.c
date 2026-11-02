#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00350d90(void);

/* fun_00350dc0 0x350DC0, 80 bytes */
void FUN_00350dc0(void)
{
    g_1de4310++;
    if (g_1de4310 >= 1800) {
        FUN_002099d0(FUN_00350d90);
    }
}
