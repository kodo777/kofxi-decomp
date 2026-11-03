#include "symbols.h"

/* FUN_0019d010 0x19D010, 32 bytes */
void FUN_0019d010(char *a, unsigned short b)
{
    char *p = (char *)((b << 3) + (int)a);
    *(short *)(p + 256) = 579;
    *(short *)(p + 260) = 480;
}
