#include "symbols.h"

/* FUN_00311a40 0x311A40, 160 bytes (needs fn.py start 0x311a40 --rodata 0x403770 0x403780 for the "SKILL.DAT" literal) */
#pragma push
#pragma opt_propagation off
void FUN_00311a40(void)
{
    char *name = "SKILL.DAT";
    char *base;
    file_loadDataSync(name, (int)g_1d509c0);
    g_1d4d940 = 0;
    g_1d4d938 = 0;
    g_1d4d930 = 0;
    g_1d4d928 = g_1d509c0[0];
    g_1d4d920 = g_1d509c4;
    base = (char *)g_1d509c0;
    g_1d50990 = (int *)(base + g_1d509c8);
    g_1d50980 = g_1d509d0;
    g_1d50988 = g_1d50a10;
}
#pragma pop
