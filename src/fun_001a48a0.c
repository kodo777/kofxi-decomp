#include "symbols.h"

extern char s_3e6948[];
extern char g_1ccf500[];
int file_loadDataFile(char *path, char *base, int off);

/* FUN_001a48a0 0x1A48A0, 32 bytes */
void FUN_001a48a0(void)
{
    file_loadDataFile(s_3e6948, g_1ccf500, 0x42000);
}
