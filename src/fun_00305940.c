/* Both bodies are the same; they differ textually (~9 vs 0xFFF6) so CW does not
 * merge them. The char store last in source lets the scheduler put it after the loads. */
#include "symbols.h"

/* pause_close 0x305940, 160 bytes */
/* desc: Clears the pause flag and the related side input bits to resume the game. */
void pause_close(void)
{
    pad_resetKeyConfigState();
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
