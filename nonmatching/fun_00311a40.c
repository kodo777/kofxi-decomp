/* NON-MATCHING best attempt: best 99.0%: register colouring only (la &g_1d509c0 is codegen node n39, created after the c4/c8 loads n37/n38; needs to be created first so it gets a3). No change (99.0%) from: 'char *base' local assigned after the call (copy-propagated away), 'g_1d509c8 + base' operand swap, int *p view p[0]/p[1]/p[2], #pragma opt_common_subs off. #pragma opt_propagation off keeps base as a user var but it lands in a5 with extra scheduling changes (64.0% assigned right after the call, 71.8% assigned after the g_1d4d928 store). Untried: opt_propagation off with base assigned just before the add; restart with fn.py start 0x311a40 --rodata 0x403770 0x403780 */
#include "symbols.h"

/* FUN_00311a40 0x311A40, 160 bytes (needs fn.py start 0x311a40 --rodata 0x403770 0x403780 for the "SKILL.DAT" literal) */
void FUN_00311a40(void)
{
    char *name = "SKILL.DAT";
    file_loadDataSync(name, (int)g_1d509c0);
    g_1d4d940 = 0;
    g_1d4d938 = 0;
    g_1d4d930 = 0;
    g_1d4d928 = g_1d509c0[0];
    g_1d4d920 = g_1d509c4;
    g_1d50990 = (int *)((char *)g_1d509c0 + g_1d509c8);
    g_1d50980 = g_1d509d0;
    g_1d50988 = g_1d50a10;
}
