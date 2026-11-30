#include "symbols.h"

/* actor_clearPushTable 0x197230, 96 bytes */
/* desc: clears the 12 by 12 table of push amounts between side members */
void actor_clearPushTable(void)
{
    int i, j;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            g_9bcf50[i][j] = 0;
        }
    }
}
