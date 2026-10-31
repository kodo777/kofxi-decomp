#include "symbols.h"

extern short g_92f118;
extern short g_9bdb18;

/* FUN_00143490 0x143490, 112 bytes */
int FUN_00143490(short *p, int flag, unsigned short n)
{
    if (*(int *)((char *)p + 0x1c) > 0) {
        if (flag != 0) {
            if (p[1] <= g_92f118 + n) {
                return 1;
            }
        } else {
            if (p[1] <= g_9bdb18 + n) {
                return 1;
            }
        }
    }
    return 0;
}
