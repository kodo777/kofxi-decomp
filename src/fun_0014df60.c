#include "symbols.h"

extern int FUN_0018a010(int p);

/* FUN_0014df60 0x14DF60, 80 bytes */
int FUN_0014df60(int a, int **b)
{
    *b = (int *)FUN_0018a010((*b)[55]);
    return (a & ~0xFFF) | 0x302;
}
