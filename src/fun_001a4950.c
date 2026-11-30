#include "symbols.h"

extern char s_3e69a0[];
extern char *g_9eb7f0;
extern char *g_9eb7e8;
extern char *g_9eb7d0;
extern char *g_1c09bf0;
extern char *g_9eb7c8;
int file_loadDataFile(char *path, char *base, int off);

/* menu_loadCsetData 0x1A4950, 128 bytes */
/* desc: Loads MENU\CSET.GRC and sets up the pointers to its sections. */
void menu_loadCsetData(void)
{
    char *p;
    file_loadDataFile(s_3e69a0, g_9eb7f0, 0x300000);
    p = g_9eb7f0;
    g_9eb7e8 = p + *(int *)(p + 4);
    g_9eb7d0 = p + *(int *)(p + 8);
    g_1c09bf0 = p + *(int *)(p + 12);
    g_9eb7c8 = p + *(int *)(p + 16);
}
