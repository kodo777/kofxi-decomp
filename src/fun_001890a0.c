#include "symbols.h"

int FUN_001890a0(int *p) {
    if (p[0x48c / 4] & 0x1F787FE1) {
        return -1;
    }
    if (p[0x490 / 4] & 3) {
        return -1;
    }
    return -((p[0x494 / 4] & 0x08000400) != 0);
}
