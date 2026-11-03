#include "symbols.h"

int FUN_00146fe0(unsigned short *a, char *b) {
    *(unsigned int *)(b + 0x410) |= 0x20;
    *(unsigned short *)(b + 0x41E) = *a;
    return 1;
}
