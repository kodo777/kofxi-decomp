#include "symbols.h"
#include "challenge.h"

/* actor_checkTauntMove 0x188430, 144 bytes */
/* desc: State check that returns the taunt move chosen by actor_checkTauntCommand unless restrict flags or a challenge setting
 * forbid it. */
short actor_checkTauntMove(char *a0)
{
    unsigned short r;
    if (g_gameMode == 7) {
        if (g_challenge.b0b != 0) {
            return -1;
        }
    }
    if (*(int *)(a0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkTauntCommand((int)a0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
