#include "symbols.h"
#include "actor.h"

/* FUN_0018acd0 0x18ACD0, 112 bytes */
unsigned char FUN_0018acd0(char *a)
{
    if (g_1d4d918 & 0x10100) {
        return 0;
    }
    if (((Actor *)a)->flags490 & 0x2000) {
        return 0;
    }
    if (((Actor *)a)->state & 0x76000) {
        return 0;
    }
    return ((((Actor *)a)->guardCancelFlags & 0x1F) != 0) ^ 1;
}
