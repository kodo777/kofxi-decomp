#include "symbols.h"

extern int FUN_00345df0();
extern void FUN_00345d70();
extern void FUN_00345db0();
extern void FUN_00346c60(int);
extern void FUN_00221af0(int, int);
extern void FUN_00224ae8(int, int);
extern void FUN_002215d8(int, void *, int, int);
extern char g_1ddeb00[];
extern int g_3d41d0;
extern int g_3d41cc;
extern void FUN_00345f70(void);

/* FUN_00345e50 0x345E50, 288 bytes */
void FUN_00345e50(void)
{
    int r = FUN_00345df0();

    switch (r) {
    case 0:
    case 8:
    case 7:
        FUN_001a39a0();
        FUN_00221af0(g_3d40a8, 3600);
        FUN_00224ae8(g_3d40a8, 0);
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 1:
    case 6:
        FUN_002215d8(g_3d40a8, g_1ddeb00, g_3d41d0, g_3d41cc);
        FUN_00345db0(FUN_00345df0, r, 3600, 0, (unsigned long)FUN_00345f70);
        break;
    case -1:
        FUN_00346c60(0);
        break;
    }
}
