#include "symbols.h"

extern void FUN_003122f0(void);
extern void FUN_0011c188(int);
extern int FUN_002741e8(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00312490(void);
extern char g_1da29d0[];
extern char g_1da29c0[];

/* FUN_00312410 0x312410, 128 bytes */
void FUN_00312410(void)
{
    FUN_003122f0();
    FUN_0011c188(0);
    if (FUN_002741e8() != 0) {
        *(int *)1 = 1;
    }
    FUN_001272d8(g_1da29d0, 0, 16);
    FUN_001272d8(g_1da29c0, 0, 16);
    FUN_002099d0(FUN_00312490);
    FUN_00312490();
}
