#include "symbols.h"

/* result_cmdCreateMessTask 0x17A9C0, 64 bytes */
/* desc: Script command that creates the message task when demo data is loaded. */
char *result_cmdCreateMessTask(char *p)
{
    if (g_9baf68 != 0) {
        result_createMessTask();
    }
    return p + 2;
}
