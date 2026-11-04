#include "symbols.h"

extern char s_405398[];
extern void FUN_0010f948(char *s);
extern int FUN_00128ef8(void);
extern void FUN_002099d0(void (*fn)(void));
extern int FUN_002ed460(int *p, int n);
extern void FUN_00350c30(void);

/* FUN_00350ba0 0x350ba0, 144 bytes */
void FUN_00350ba0(void)
{
    FUN_0010f948(s_405398);
    if (g_9e9490 != 0) {
        FUN_002099d0(FUN_00350c30);
        FUN_00350c30();
        return;
    }
    g_1dfbec0 = FUN_00128ef8();
    if (FUN_002ed460(&g_1dfbec0, 4) != 0) {
        FUN_002099d0(FUN_00350c30);
        FUN_00350c30();
    }
}
