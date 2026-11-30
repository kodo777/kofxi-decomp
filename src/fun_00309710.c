#define g_1d31e50 g_1d31e50_symbols_h
#define g_1d31e58 g_1d31e58_symbols_h
#include "symbols.h"
#undef g_1d31e50
#undef g_1d31e58
extern char *g_1d31e50;   /* heap block */
extern char *g_1d31e58;

/* stage_parseModelData 0x309710, 32 bytes */
/* desc: Sets the secondary buffer pointer past the loaded stage data and parses the model sections. */
void stage_parseModelData(void)
{
    g_1d31e58 = g_1d31e50 + 0x200000;
    stage_parseStageData();
}
