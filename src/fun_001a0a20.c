#include "symbols.h"

extern void side_setEntryContinue(int slot);

/* side_setContinueStates 0x1A0A20, 176 bytes */
/* desc: for each previous player clears its prompt flags and sets the entry state used when going to the Continue scene */
void side_setContinueStates(void)
{
    int i;

    for (i = 0; i < g_9bdaa0; i = (i + 1) & 0xff) {
        int m = 1 << (i & 0xff);
        if (g_9bdb00 & m) {
            g_9bdaf0 &= ~m;
            g_9bdaf0 &= ~(m * 4);
            side_setEntryContinue(i);
        }
    }
}
