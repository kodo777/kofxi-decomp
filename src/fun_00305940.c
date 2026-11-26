/* Both bodies are the same; they differ textually (~9 vs 0xFFF6) so CW does not
 * merge them. The char store last in source lets the scheduler put it after the loads. */
#include "symbols.h"

/* FUN_00305940 0x305940, 160 bytes */
void FUN_00305940(void)
{
    FUN_001a3180();
    if (g_gameMode == 8) {
        g_9bea22 &= ~9;
        g_9bea2e &= ~9;
        g_9e9738 = 0;
    } else {
        g_9bea22 = g_9bea22 & 0xFFF6;
        g_9bea2e = (unsigned short)(g_9bea2e & 0xFFF6);
        g_9e9738 = 0;
    }
}
