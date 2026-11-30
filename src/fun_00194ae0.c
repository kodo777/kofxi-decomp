#include "symbols.h"

extern char *g_9bd148;
extern short actor_checkDefenderBoxFlag(void);

/* actor_checkBoxPairs 0x194AE0, 288 bytes */
/* desc: Loops over the enabled attack boxes of one actor against the enabled boxes of the other. */
int actor_checkBoxPairs(void)
{
    unsigned short i;
    unsigned short j;
    unsigned char a;
    unsigned char b;

    a = ((unsigned char *) g_9bd148)[0x8B] & ((unsigned char *) g_9bd148)[0x8A];
    b = ((unsigned char *) g_9bd0c8)[0x8B] & ((unsigned char *) g_9bd0c8)[0x8A];
    for (i = 0; i < 4; i++) {
        if (a & (1 << i)) {
            if (*(unsigned short *) (g_9bd148 + 0x90) & 3)
                return -1;
            for (j = 0; j < 4; j++) {
                if ((b & (1 << j)) && actor_checkDefenderBoxFlag() != -1)
                    actor_checkBoxPair(i, j);
            }
        }
    }
    return 0;
}
