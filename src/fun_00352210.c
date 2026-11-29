#include "symbols.h"

/* challenge_resetUiState 0x352210, 48 bytes */
/* desc: resets the shared step counters and flags used by the challenge select and result screens */
void challenge_resetUiState(void)
{
    g_1dde810 = 0;
    g_1dde7d0 = 0;
    g_1dde7c8 = 0;
    g_1dde7c0 = 1;
    g_1dde7e0 = 0;
}
