#include "symbols.h"

int FUN_00143850(char *p, unsigned short v) {
    if (v != 0xffff) {
        *(short *)(p + 0xf2) = v;
    } else {
        *(unsigned char *)(p + 0x438) |= 4;
    }
    return 1;
}
