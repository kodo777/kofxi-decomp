#include "symbols.h"

/* menu_getMessageImageEntry 0x301110, 32 bytes */
/* desc: Returns a message image entry through the offset table at the start of the loaded message data. */
char *menu_getMessageImageEntry(unsigned short idx)
{
    return g_9eb7d8 + ((int *)g_9eb7d8)[idx];
}
