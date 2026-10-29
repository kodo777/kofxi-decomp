/* NON-MATCHING best attempt: identical if/else branches get merged by CW (-O4,p); switch variant keeps both bodies but emits beq/b instead of bne fallthrough and different scheduling. Tried if/else, volatile read, inline helper, switch, locals. */
#include "symbols.h"

/* FUN_00305940 0x305940, 160 bytes */
void FUN_00305940(void)
{
    unsigned short a, b;

    FUN_001a3180();
    switch (g_gameMode) {
    case 8:
        a = g_9bea22;
        b = g_9bea2e;
        g_9e9738 = 0;
        g_9bea22 = a & 0xFFF6;
        g_9bea2e = b & 0xFFF6;
        break;
    default:
        a = g_9bea22;
        b = g_9bea2e;
        g_9e9738 = 0;
        g_9bea22 = a & 0xFFF6;
        g_9bea2e = b & 0xFFF6;
        break;
    }
}
