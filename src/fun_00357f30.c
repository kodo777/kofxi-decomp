#include "symbols.h"

extern unsigned char g_3d9960[];
void unlock_queueFlag(unsigned short a);

/* unlock_queueForChara 0x357F30, 96 bytes */
/* desc: Queues the unlocks that the 12-entry table lists for the given character id. */
void unlock_queueForChara(unsigned char a)
{
    unsigned int i;
    unsigned char *p = g_3d9960;

    for (i = 0; i < 12; i++) {
        if (a == p[0]) {
            unlock_queueFlag(p[1]);
        }
        p += 2;
    }
}
