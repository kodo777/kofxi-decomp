#include "symbols.h"

extern void FUN_00345790(void);
extern char s_405110[];
extern char g_1ddeb00[];
extern char *g_3d4040;
extern int FUN_00129e28(char *a, char *b);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344fa0(int);
extern void FUN_00345e00(void);

/* FUN_00345570 0x345570, 288 bytes */
void FUN_00345570(void)
{
    if (*(unsigned short *)g_3d4050 == 0xffff) {
        g_1dfbe90 = 40;
        FUN_00156350((int)FUN_00345790, (SceneFn)FUN_00344fa0);
        return;
    }
    if (*(unsigned short *)g_3d4058 == 0xffff) {
        g_1dfbe90 = 41;
        FUN_00156350((int)FUN_00345790, (SceneFn)FUN_00344fa0);
        return;
    }
    if (FUN_00129e28(g_3d4040 + g_1de4378 * 0x1340 + 0xf00, s_405110)) {
        g_1dfbe90 = 42;
        FUN_00156350((int)FUN_00345790, (SceneFn)FUN_00344fa0);
        return;
    }
    FUN_00127120(g_1ddeb00, g_3d4040 + g_1de4378 * 0x1340, 0x1340);
    FUN_002099d0(FUN_00345e00);
}
