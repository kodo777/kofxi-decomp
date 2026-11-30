#include "symbols.h"

/* menu_loadMcMessageData 0x1A4740, 128 bytes */
/* desc: Loads the MC message data file (PG00, PG01 or MC%02X) for a message id into the shared menu buffer. */
void menu_loadMcMessageData(int a)
{
    char buf[256];

    if (a == 1000) {
        FUN_001297c8(buf, s_3e68b8, a);
    } else if (a == 1001) {
        FUN_001297c8(buf, s_3e68c8, a);
    } else {
        FUN_001297c8(buf, s_3e68d8, a);
    }
    file_loadDataSync(buf, (int)g_9eb7d8);
}
