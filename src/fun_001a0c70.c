#include "symbols.h"

/* desc: Clears the side's ready bit and the low two entry-prompt flags. */
void side_clearReady(int arg0) {
    unsigned char bit = 1 << (arg0 & 0xFF);
    g_9bdae0 &= 0xFC;
    g_9bdad8 &= (unsigned char)~bit;
}
