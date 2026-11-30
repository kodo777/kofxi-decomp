#include "symbols.h"

extern char s_3e6980[];
extern char s_3e6990[];
extern char *g_9eb7e8;
int file_loadDataFile(char *path, char *base, int off);
void stage_loadMenuBg(char *s);

/* net_loadBbmMenuData 0x1A4910, 64 bytes */
/* desc: Loads BBM\BBM.GRC and the KOF_N.BIN menu background. */
void net_loadBbmMenuData(void)
{
    file_loadDataFile(s_3e6980, g_9eb7e8, 0x300000);
    stage_loadMenuBg(s_3e6990);
}
