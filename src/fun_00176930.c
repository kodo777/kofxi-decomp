#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned short pad_getSlotInput(int a, int b);

/* pad_isAnyActiveButtonPressed 0x176930, 128 bytes */
/* desc: ORs pad input of active players and tests button mask 0x1f00 */
int pad_isAnyActiveButtonPressed(void)
{
    int i;
    int r = 0;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) {
            r = (r | pad_getSlotInput(i, 2)) & ~0x2000;
        }
    }
    return (r & 0x1f00) != 0;
}
