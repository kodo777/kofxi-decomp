#include "symbols.h"
#include "actor.h"

/* FUN_00168ce0 0x168CE0, 80 bytes */
int FUN_00168ce0(char *arg0)
{
    int flags = ((Actor *)arg0)->state;
    int r;
    if (flags & 0x20000000) {
        r = 1;
    } else if (flags & 0x40000000) {
        r = 2;
    } else {
        int v = ((Actor *)arg0)->s18;
        if (v < 0) {
            r = 2;
        } else {
            r = v > 0;
        }
    }
    return r;
}
