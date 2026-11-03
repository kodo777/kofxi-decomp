#include "symbols.h"

/* FUN_0019d110 0x19D110, 32 bytes */
void FUN_0019d110(char *a, unsigned short i)
{
    char *p = (char *)(i * 8) + (int)a;
    *(short *)(p + 256) = 0x203;
    *(short *)(p + 260) = 0x12C;
}
