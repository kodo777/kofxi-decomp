#include "symbols.h"

/* file_getPackEntry 0x32C8B0, 48 bytes */
/* desc: Returns the address of entry n in a pack slot using the pack's offset table. */
int file_getPackEntry(int idx, int n)
{
    char *p = (char *)(&g_1dcf380)[idx];
    int i = n + 1;
    return (int)p + *(int *)(p + i * 4);
}
