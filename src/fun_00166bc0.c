#include "symbols.h"

/* FUN_00166bc0 0x166BC0, 128 bytes */
int FUN_00166bc0(int a, int b)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (!g_checkTable[i](a, b)) {
            return 0;
        }
    }
    return 1;
}
