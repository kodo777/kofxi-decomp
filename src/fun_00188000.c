#include "symbols.h"
#include "challenge.h"

/* actor_checkThrowEscapeMove 0x188000, 176 bytes */
/* desc: State check that returns the move chosen by actor_checkThrowEscape unless restrict flags forbid it, and sets a challenge
 * mode flag when it succeeds. */
short actor_checkThrowEscapeMove(char *p)
{
    unsigned short r;

    if (*(unsigned int *)(p + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkThrowEscape(p);
    if (r == 0xffff) {
        return -1;
    }
    if (g_gameMode == 7) {
        if (((*(unsigned int *)(p + 0xdc) & 0xc) >> 2) == g_9e9720) {
            g_challenge.w0c |= 1;
        }
    }
    return r;
}
