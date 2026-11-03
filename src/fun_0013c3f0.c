#include "symbols.h"

extern int FUN_0018a010(int);
extern void FUN_0013da20(void *);
extern void FUN_0013faf0(int, void *);

/* fun_0013c3f0 0x13C3F0, 128 bytes */
void FUN_0013c3f0(int *p)
{
    if (FUN_0018a010(p[55]) != 0) {
        g_415cb8 = 0;
        g_415cb0 = 0;
        FUN_0013da20(p);
        if (g_gameMode == 8) {
            FUN_0013faf0(0, p);
        } else {
            FUN_0013faf0(2, p);
        }
    }
}
