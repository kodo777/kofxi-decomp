#include "symbols.h"

/* FUN_00168ce0 0x168CE0, 80 bytes */
int FUN_00168ce0(char *arg0)
{
    int flags = *(int *)(arg0 + 0x48c);
    int r;
    if (flags & 0x20000000) {
        r = 1;
    } else if (flags & 0x40000000) {
        r = 2;
    } else {
        int v = *(int *)(arg0 + 0x18);
        if (v < 0) {
            r = 2;
        } else {
            r = v > 0;
        }
    }
    return r;
}
