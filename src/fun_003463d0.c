#include "symbols.h"

extern int FUN_00221870(int);
extern void FUN_00346460(void);
extern void FUN_00346420(void);
extern void FUN_002099d0(void (*fn)(void));

/* fun_003463d0 0x3463D0, 80 bytes */
void FUN_003463d0(void)
{
    if (FUN_00221870(g_3d40a8) == 0) {
        FUN_00346460();
        return;
    }
    FUN_002099d0(FUN_00346420);
}
