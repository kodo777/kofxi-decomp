#include "symbols.h"

void FUN_00180130(char *p) {
    int f = *(int *)(p + 0x530);
    if (f & 0x400) {
        *(int *)(p + 0x494) |= 0x1600;
    } else if (f & 0x800) {
        *(int *)(p + 0x494) |= 0x1a00;
    }
}
