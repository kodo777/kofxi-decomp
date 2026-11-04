#include "symbols.h"

void charRes_resetAll(void) {
    int i;
    for (i = 0; i < 128; i++) {
        g_charSlot[i] = 0xFF;
        g_9bbc40[i] = 0xFF;
    }
    for (i = 0; i < 19; i++) {
        charRes_clear(&g_charRes[i]);
    }
    g_charResCount = 0;
}
