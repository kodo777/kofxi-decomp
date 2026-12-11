/* NON-MATCHING best attempt: best 99.0%: call-arg order fixed (97.7->99.0) by 'char *name = "SKILL.DAT"; file_loadDataSync(name, ...)' - a local evaluated before the call puts its lui first (IR order tie, scheduler rule: ties keep statement order; args are otherwise emitted right-to-left); restart with fn.py start 0x311a40 --rodata 0x403770 0x403780 (literal is SKILL.DAT; extern s_403770 gives identical code). Left: register colouring only, &g_1d509c0 gets a2 and the loaded c4/c8 values a3 (target the reverse); not scheduling. No change from: struct Hdr view of g_1d509c0 (same code), offset in a local, off+base; (int)g_1d509c0 in the add CSEs the address across the call into s0 (56.8%). Next: permuter on the a2/a3 allocation */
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
