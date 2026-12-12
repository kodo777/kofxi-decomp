#include "symbols.h"

extern unsigned char g_9e7ec0[];
extern unsigned char g_9cb250[];

/* FUN_002fd280 0x2FD280, 64 bytes */
int FUN_002fd280(void)
{
    int r = save_bytesDiffer(g_9e7ec0, g_9cb250, 18);
    if (r != 0) {
        r = 1;
    }
    return r;
}
