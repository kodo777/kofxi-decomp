#include "symbols.h"

extern unsigned char tbl_3dc870[];

/* FUN_0013e6a0 0x13E6A0, 32 bytes */
unsigned char FUN_0013e6a0(int a)
{
    return tbl_3dc870[a & 0xff];
}
