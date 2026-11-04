#include "symbols.h"

extern signed char FUN_00198080(unsigned char a, unsigned char b);
extern int FUN_0019c130(int a, int b, int c, int d, int e);

/* FUN_0019c060 0x19C060, 160 bytes */
int FUN_0019c060(int a, int b, int c, int d)
{
    if (FUN_00198080(0, 0) == -1) {
        if (FUN_0019c130(g_9bd4e0, a, b, c, d) != 0) {
            return 1;
        }
    }
    return 0;
}
