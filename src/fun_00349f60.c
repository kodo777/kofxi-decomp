#include "symbols.h"

extern void FUN_0034a040(int a);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern char *g_3d4060;
extern void (*g_1dfbe80)(void);
extern int g_1dfbe88;
extern unsigned short g_1dfbe96;

/* FUN_00349f60 0x349F60, 224 bytes */
void FUN_00349f60(void)
{
    FUN_0034a040(1);
    g_1de4378 = g_1dfbe96;
    switch (g_1dfbe88) {
    case 1:
        FUN_00127120(&g_9bef90[g_1dfbe96], g_3d4060 + 0x220, 0x20);
        break;
    case 2:
        FUN_00127120(&g_9bece0[g_1dfbe96], g_3d4060 + 0x220, 0x20);
        break;
    default:
        g_1de4378 = 0;
        g_1dfbe80 = 0;
        g_1dfbe88 = 0;
        break;
    }
    FUN_002099d0(FUN_00349970);
}
