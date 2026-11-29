#include "symbols.h"

void unlock_queueFlag(unsigned short a);

/* challenge_queuePlayCountUnlocks 0x353C40, 160 bytes */
/* desc: queues further unlock flags once the challenge counter at g_9bec78 reaches 100, 150 and 200 */
void challenge_queuePlayCountUnlocks(void)
{
    if (g_9bec78 >= 100) {
        unlock_queueFlag(0x2000);
    }
    if (g_9bec78 >= 150) {
        unlock_queueFlag(0x80);
    }
    if (g_9bec78 >= 200) {
        unlock_queueFlag(0x20);
        unlock_queueFlag(0x40);
        unlock_queueFlag(0x100);
        unlock_queueFlag(0x800);
        unlock_queueFlag(0x1000);
        unlock_queueFlag(0x200);
        unlock_queueFlag(0x400);
    }
}
