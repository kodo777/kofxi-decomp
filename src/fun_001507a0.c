#include "symbols.h"

/* pad_resetButtonConfig 0x1507A0, 64 bytes */
/* desc: Resets the five-entry button assignment table to the default order 0 to 4. */
void pad_resetButtonConfig(void)
{
    g_92ef30 = 0;
    g_92ef32 = 1;
    g_92ef34 = 2;
    g_92ef36 = 3;
    g_92ef38 = 4;
}
