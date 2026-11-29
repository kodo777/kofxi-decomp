#include "symbols.h"
#include "challenge.h"

/* challenge_isFlag8000Set 0x3542B0, 64 bytes */
/* desc: returns 1 in challenge mode when flag 0x8000 is set in the challenge flags */
int challenge_isFlag8000Set(void)
{
    if (g_gameMode == 7 && (g_challenge.flags & 0x8000)) {
        return 1;
    }
    return 0;
}
