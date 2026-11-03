#include "symbols.h"

extern void FUN_0010cee0();
extern void FUN_001017f0();
extern void FUN_00101150();

/* fun_0020c110 0x20C110, 112 bytes */
void FUN_0020c110(int arg)
{
    char buf[96];
    FUN_001014c8(buf, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
    FUN_0010cee0(0);
    FUN_001017f0(buf, arg);
    FUN_00101150(0, 0);
}
