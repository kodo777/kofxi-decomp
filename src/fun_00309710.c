#define g_1d31e50 g_1d31e50_symbols_h
#define g_1d31e58 g_1d31e58_symbols_h
#include "symbols.h"
#undef g_1d31e50
#undef g_1d31e58
extern char *g_1d31e50;   /* heap block */
extern char *g_1d31e58;

/* FUN_00309710 0x309710, 32 bytes */
void FUN_00309710(void)
{
    g_1d31e58 = g_1d31e50 + 0x200000;
    FUN_00309630();
}
