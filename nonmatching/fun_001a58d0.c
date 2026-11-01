/* NON-MATCHING best attempt: best 0.0%: C written (jal 1a50c0(&a,&b); printf-like 1284a8(s_3e69b0,a,b)) but unit range 0x1a58d0-0x1a63b0 swallows non-queued asm functions 1a5908/1a5a68/1a5ed8/1a6158 (ei/sync), link fails with undefined refs; needs unit range limited to 0x1a5908 */
#include "symbols.h"

extern void FUN_001284a8();
extern void FUN_001a50c0(int *a, int *b);
extern char s_3e69b0[];

/* FUN_001a58d0 0x1A58D0, 56 bytes */
void FUN_001a58d0(void)
{
    int a, b;
    FUN_001a50c0(&a, &b);
    FUN_001284a8(s_3e69b0, a, b);
}
