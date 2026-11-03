/* NON-MATCHING best attempt: best 95.0%: only register allocation differs (target ptr in v1, const in a1; ours ptr in a0, const in v1, sll into a1). Tried ptr-arith order, int b & 0xffff, struct array, short* indexing, short temp, unsigned i */
#include "symbols.h"

/* FUN_0019d050 0x19D050, 32 bytes */
void FUN_0019d050(char *a, unsigned short b)
{
    char *p = (char *)((b << 3) + (int)a);
    *(short *)(p + 256) = 64;
    *(short *)(p + 260) = 0;
}
