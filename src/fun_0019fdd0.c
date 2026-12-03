#include "symbols.h"

/* side_applyContinueLimit 0x19FDD0, 144 bytes */
/* desc: Sets the limit that a side's counter is checked against before Continue or GameOver, from a game setting. */
void side_applyContinueLimit(void)
{
    switch (g_settings.b06) {
    case 0: g_9bda18 = -1; break;
    case 1: g_9bda18 = 10; break;
    case 2: g_9bda18 = 20; break;
    case 3: g_9bda18 = 30; break;
    case 4: g_9bda18 = 1; break;
    }
}
