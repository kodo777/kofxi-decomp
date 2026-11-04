#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned short FUN_00171b30(int a, int b);

/* FUN_00176930 0x176930, 128 bytes */
int FUN_00176930(void)
{
    int i;
    int r = 0;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) {
            r = (r | FUN_00171b30(i, 2)) & ~0x2000;
        }
    }
    return (r & 0x1f00) != 0;
}
