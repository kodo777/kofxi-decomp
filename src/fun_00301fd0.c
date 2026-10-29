#include "symbols.h"

/* FUN_00301fd0 0x301FD0, 80 bytes */
void FUN_00301fd0(void)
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
