/* NON-MATCHING best attempt: best 97.4%: ok flag emits addiu not daddiu a1,1; final compare uses slt v0 not slt at. Tried int/long/char/uchar ok, >= vs !(<), nested if, if/else returns */
#include "symbols.h"

extern short g_9bdb18;

/* FUN_001820a0 0x1820A0, 112 bytes */
int FUN_001820a0(char *a)
{
    short *p;
    char ok;
    *(int *)(a + 0x530) |= 0x20000;
    p = *(short **)(a + 0x51c);
    ok = 0;
    if (p == 0) {
        return 1;
    }
    if (*(int *)(p + 14) > 0) {
        ok = 1;
    }
    if (ok) {
        if (g_9bdb18 + 0x128 >= p[1]) {
            return 1;
        }
    }
    return 0;
}
