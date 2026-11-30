#include "symbols.h"
#include "include_asm.h"

extern void FUN_001284a8();
extern void heap_getFreeStats(int *a, int *b);
extern char s_3e69b0[];

/* debug_printHeapFree 0x1A58D0, 56 bytes */
/* desc: Fetches the heap free statistics and passes both values to a format-string print routine. */
void debug_printHeapFree(void)
{
    int a, b;
    heap_getFreeStats(&a, &b);
    FUN_001284a8(s_3e69b0, a, b);
}

/* library functions inside the unit range, not part of the queue: keep these lines */
INCLUDE_ASM("build/asm_inc", FUN_001a5908);
INCLUDE_ASM("build/asm_inc", FUN_001a5a68);
INCLUDE_ASM("build/asm_inc", FUN_001a5ed8);
INCLUDE_ASM("build/asm_inc", FUN_001a6158);
