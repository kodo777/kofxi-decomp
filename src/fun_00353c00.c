#include "symbols.h"

/* challenge_isAllCleared 0x353C00, 64 bytes */
/* desc: returns 1 only if all 40 entries of the challenge record array at g_9bec50 are non-zero */
int challenge_isAllCleared(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        if (g_9bec50[i] == 0)
            return 0;
    }
    return 1;
}
