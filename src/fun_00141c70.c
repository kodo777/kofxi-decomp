#include "symbols.h"

void FUN_00141c70(char *p) {
    *(int *)(p + 0x3f8) = *(int *)(p + 0x3fc);
    *(unsigned char *)(p + 0x438) &= 0xfb;
    *(unsigned char *)(p + 0x438) |= 2;
    *(short *)(p + 0x404) = 0;
}
