#include "symbols.h"

/* stage_getScaledNodePos 0x30B940, 64 bytes */
/* desc: Copies the vector at offset 0x30 of the source and scales it by its w component. */
void stage_getScaledNodePos(char *a, char *b)
{
    FUN_00103ac8(a, b + 0x30);
    FUN_00103740(a, a, *(float *)(a + 0xc));
}
