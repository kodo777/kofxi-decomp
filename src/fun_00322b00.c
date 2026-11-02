#include "symbols.h"

/* FUN_00322b00 0x322B00, 64 bytes */
void FUN_00322b00(void *p)
{
    FUN_0019f590(p, 0, 20);
    *(unsigned short *)((char *)p + 16) = 0xffff;
}
