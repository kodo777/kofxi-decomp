/* NON-MATCHING best attempt: best 86.7%: retry 20261122: reading back the just-stored global (g_1ddea50 = (char*)g_1ddea58 + 0x500000; g_1ddea48 = g_1ddea50 + 0x100000) DOES produce 'lui at; addu' (83.2%) but base goes in v1 and sum in a0 (target: same reg a0 for both, a0 freed after li a0,1 stores); int* +0x140000 and chained g_1ddea40 = g_1ddea48 = ... same 83.2%. Next: combine read-back form with a reassigned char* local, or reorder the g_1ddea68 store */
#include "symbols.h"

extern char *g_1ddea50;
extern char D_0105E880[];
extern char g_1dde970[];
extern char g_1dde910[];
void FUN_00341170(void);
void FUN_00341190(void);

/* FUN_00340fb0 0x340FB0, 208 bytes */
void FUN_00340fb0(void)
{
    int a;
    g_1ddea64 = 0;
    g_1ddea60 = 1;
    g_1ddea74 = 1;
    a = (int)&D_0105E880[0];
    g_1ddea58 = (int *)a;
    g_1ddea50 = (char *)(a = a + 0x500000);
    g_1ddea68 = 0;
    a = a + 0x100000;
    g_1ddea48 = (char *)a;
    g_1ddea40 = (char *)a;
    FUN_00341170();
    FUN_00341190();
    FUN_001014c8(&g_1dde970, 0x3480, 4, 0x13, 0, 0, 0x70, 0x50);
    FUN_001014c8(&g_1dde910, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
}
