#include "symbols.h"
extern char *g_9bd148;

int FUN_00194fb0(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) > 12) {
        if (!(((unsigned char *)g_9bd148)[0x8c] & 0x1))
            return 0;
    }
    return -1;
}
