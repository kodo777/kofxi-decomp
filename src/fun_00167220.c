#include "symbols.h"

extern int FUN_00171ab0(int a);
extern void FUN_00167260(int a, int b, int c);

/* FUN_00167220 0x167220, 64 bytes */
void FUN_00167220(char *a, unsigned short *b)
{
    FUN_00167260(FUN_00171ab0(*(int *)(a + 0xdc)), b[2], b[7]);
}
