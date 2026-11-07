/* NON-MATCHING best attempt: best 98.5%: only load order of g_1c0a490/g_1c0a498 in 2nd store differs (target loads ptr first, ours idx first); tried flat expr, swapped operand order, array index, local char* temps, struct array */
#include "symbols.h"

void FUN_0020c0f0(void);

typedef struct S20c040 {
    __int128 a;
    __int128 b;
    char pad[0x80];
} S20c040;

/* FUN_0020c040 0x20C040, 176 bytes */
void FUN_0020c040(void)
{
    ((S20c040 *)g_1c0a490)->a = 0;
    *(int *)g_1c0a490 = g_1c0a498 * 10 + 0x10000000;
    ((S20c040 *)g_1c0a490)[g_1c0a498].b = 0;
    *(int *)&((S20c040 *)g_1c0a490)[g_1c0a498].b = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, (void *)g_1c0a490);
    while (g_1000a000 & 0x100) {
    }
    FUN_0020c0f0();
}
