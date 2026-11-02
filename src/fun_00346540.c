#include "symbols.h"

extern int FUN_00221870(int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00346590(void);

/* fun_00346540 0x346540, 80 bytes */
void FUN_00346540(void)
{
    if (FUN_00221a58(g_3d40a8) == 6) {
        FUN_00221870(g_3d40a8);
        FUN_002099d0(FUN_00346590);
    }
}
