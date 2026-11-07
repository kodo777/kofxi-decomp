#include "symbols.h"

extern int FUN_00345df0();
extern void FUN_00345d70();
extern void FUN_00346c60(int);
extern void FUN_00221660(int);
extern void FUN_002099d0(void *);
extern void FUN_00346100();

/* FUN_00345f70 0x345F70, 208 bytes */
void FUN_00345f70(void)
{
    int r = FUN_00345df0();

    switch (r) {
    case 1:
    case 6:
    case 7:
        FUN_00346c60(0);
        break;
    case 2:
        FUN_00221660(g_3d40a8);
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 3:
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 4:
        FUN_002099d0(FUN_00346100);
        break;
    case 0:
    case 5:
        break;
    case -1:
        FUN_00346c60(0);
        break;
    }
}
