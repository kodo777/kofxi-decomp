#include "symbols.h"

extern void FUN_0020b9b0(char *a0, char *a1, unsigned char a2);

/* FUN_00204b00 0x204B00, 16 bytes */
void FUN_00204b00(char *a0, int a1, short a2)
{
    FUN_0020b9b0(a0, (char *)(a1 + 16), a2);
}
