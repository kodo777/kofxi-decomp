#include "symbols.h"

extern int FUN_00346f20(void);
extern void FUN_00346c60(int);
extern void FUN_00345d70(void *, int, int, int);
extern void FUN_0020f5b0(int);
extern void FUN_002099d0(SceneFn);

/* FUN_00347010 0x347010, 176 bytes */
void FUN_00347010(void)
{
    int r = FUN_00346f20();
    switch (r) {
    case 1:
        FUN_0020f5b0(g_1ddeab8);
        FUN_00345d70((void *)FUN_00346f20, r, 6000, 6);
        break;
    case 0:
        FUN_002099d0(g_92f78c);
        break;
    case -2:
        FUN_00346c60(13);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -1:
    case 5:
        FUN_00346c60(15);
        break;
    }
}
