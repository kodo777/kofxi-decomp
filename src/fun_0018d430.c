#include "symbols.h"

void FUN_0018d430(void) {
    int i;
    for (i = 0; i < 128; i++) {
        g_charSlot[i] = 0xFF;
        g_9bbc40[i] = 0xFF;
    }
    for (i = 0; i < 19; i++) {
        FUN_0018d4f0(g_charRes + i * 0x98);
    }
    g_charResCount = 0;
}
