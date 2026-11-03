#include "symbols.h"

extern int g_9bd170;

/* FUN_00195a30 0x195A30, 64 bytes */
int FUN_00195a30(int a, unsigned char b)
{
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    return -((unsigned char)(b - 15) < 14);
}
