#include "symbols.h"

int FUN_00188680(char *p) {
    if (!(*(unsigned int *)(p + 0x490) & 3)) {
        return -((*(unsigned int *)(p + 0x494) & 0x08000400) != 0);
    }
    return -1;
}
