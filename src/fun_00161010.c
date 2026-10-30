#include "symbols.h"

/* FUN_00161010 0x161010, 48 bytes */
int FUN_00161010(int a, int b)
{
    return ((unsigned)((a & 0xFF) * b) >> 16) + (((a >> 16) * b) + ((unsigned)(((a >> 8) & 0xFF) * b) >> 8));
}
