#include "symbols.h"

int FUN_0013e0b0(char *p) {
    int v = *(int *)(p + 0x48C);
    if (v & 0x20000000) return 0;
    if (v & 0x40000000) return 1;
    return 2;
}
