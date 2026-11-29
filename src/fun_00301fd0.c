#include "symbols.h"

/* file_invalidateLoadCache 0x301FD0, 80 bytes */
/* desc: fills the table of currently loaded resource ids with 0xFF so the next request reloads */
void file_invalidateLoadCache(void)
{
    int i = 0;
    unsigned char *p = g_unk_1cb0c70;

    do {
        p[0] = 0xff;
        i += 6;
        p[1] = 0xff;
        p[2] = 0xff;
        p[3] = 0xff;
        p[4] = 0xff;
        p[5] = 0xff;
        p += 6;
    } while (i < 7);
    g_unk_1cb0c70[i] = 0xff;
}
