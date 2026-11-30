#include "symbols.h"

extern char s_3e6948[];
extern char g_1ccf500[];
int file_loadDataFile(char *path, char *base, int off);

/* net_loadBbmCharData 0x1A48A0, 32 bytes */
/* desc: Loads BBM\CHAR.GRC for the network battle start. */
void net_loadBbmCharData(void)
{
    file_loadDataFile(s_3e6948, g_1ccf500, 0x42000);
}
