/* NON-MATCHING best attempt: best 99.7%: only line 22 differs, addu v0,v0,a1 (idx*160 + base) vs ours addu v0,a1,v0; CW canonicalizes operand order. Tried base+idx, idx*160+base, int cast, array-of-char[160] indexing; g_1c0a490 declared int so uses cast to char* */
#include "symbols.h"

void FUN_0020c0f0(void);

/* FUN_0020d380 0x20D380, 176 bytes */
void FUN_0020d380(void)
{
    char *t;
    *(__int128 *)g_1c0a490 = 0;
    *(int *)g_1c0a490 = g_1c0a080 * 10 + 0x10000000;
    t = (char *)g_1c0a490;
    t = (char *)&((char (*)[160])t)[g_1c0a080];
    *(__int128 *)(t + 16) = 0;
    *(int *)(t + 16) = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, (void *)g_1c0a490);
    while (g_1000a000 & 0x100) {
    }
    FUN_0020c0f0();
}
