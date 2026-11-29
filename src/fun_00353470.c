#include "symbols.h"
#include "challenge.h"

/* challenge_resetState 0x353470, 144 bytes */
/* desc: clears the whole challenge progress state including the phase byte */
void challenge_resetState(void)
{
    g_challenge.b01 = 0;
    g_challenge.step = 0;
    g_challenge.b0b = 0;
    g_challenge.b08 = 0;
    g_challenge.b09 = 0;
    g_challenge.w04 = 0;
    g_challenge.b0a = 0;
    g_challenge.w0c = 0;
    g_challenge.w10 = 0;
    g_challenge.flags = 0;
    g_challenge.w18 = 0;
    g_challenge.w1c = 0;
    g_challenge.w20 = 0;
    g_challenge.w24 = 0;
    g_challenge.w28 = 0;
    g_challenge.h32 = 0;
    g_challenge.b44 = 0;
}
