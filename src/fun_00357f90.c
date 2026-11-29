#include "symbols.h"

void unlock_queueFlag(unsigned short a);

/* unlock_queueByGameCount 0x357F90, 160 bytes */
/* desc: Queues unlocks as the game-mode-6 completion counter reaches 5, 10, 15, 20 and 25. */
void unlock_queueByGameCount(void)
{
    if (g_9bec44 >= 5) unlock_queueFlag(4);
    if (g_9bec44 >= 10) unlock_queueFlag(1);
    if (g_9bec44 >= 15) unlock_queueFlag(2);
    if (g_9bec44 >= 20) unlock_queueFlag(8);
    if (g_9bec44 >= 25) unlock_queueFlag(16);
}
