#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern int FUN_0018b570(char *p);

/* bullet_cmdJumpIfFlag498Bit1 0x147F40, 80 bytes */
/* desc: Script command that jumps when bit 1 of the object's flags at +0x498 is set. */
int bullet_cmdJumpIfFlag498Bit1(unsigned short *a, char *b)
{
    unsigned short v = *a;
    if (FUN_0018b570(b)) {
        FUN_00143850(b, v);
    }
    return 1;
}
