#include "symbols.h"
#include "challenge.h"

extern unsigned short FUN_00169fa0(int a0);

/* FUN_00188430 0x188430, 144 bytes */
short FUN_00188430(char *a0)
{
    unsigned short r;
    if (g_gameMode == 7) {
        if (g_challenge.b0b != 0) {
            return -1;
        }
    }
    if (*(int *)(a0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = FUN_00169fa0((int)a0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
