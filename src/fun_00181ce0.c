#include "symbols.h"

extern int FUN_001601a0(unsigned short *p);

/* FUN_00181ce0 0x181CE0, 48 bytes */
short FUN_00181ce0(char *p)
{
    return FUN_001601a0((unsigned short *)(p + 0x268));
}
