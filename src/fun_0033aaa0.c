#include "symbols.h"

/* FUN_0033aaa0 0x33AAA0, 160 bytes */
unsigned char FUN_0033aaa0(unsigned *p, unsigned char v)
{
    if (g_gameMode != 8) {
        return v;
    }
    switch (g_practice.o0) {
    case 2:
        goto end;
    }
    if (g_practice.o1 != 11 && g_practice.o3 == 1 && g_sides[(p[55] & 0xc) >> 2].b07 == 0) {
        v = 6;
    }
end:
    return v;
}
