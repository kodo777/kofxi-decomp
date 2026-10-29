#include "symbols.h"

void FUN_00339e90(int a, int b, int c) {
    if (c != 0) {
        FUN_003396f0(a, b, s_404d68, 0);
        FUN_003396f0(a + 0x48, b, s_404d70, 1);
    } else {
        FUN_003396f0(a, b, s_404d78, 1);
        FUN_003396f0(a + 0x48, b, s_404d80, 0);
    }
}
