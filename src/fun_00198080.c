#include "symbols.h"

extern int g_9bd430[];

/* FUN_00198080 0x198080, 192 bytes */
signed char FUN_00198080(unsigned char a, unsigned char b)
{
    int i;
    signed char r;
    r = -1;
    for (i = a;i <= b; i++) {
        int v = g_9bd430[i];
        if (v == -2) {
            r = -2;
        } else if (v == -3) {
            return -3;
        } else if (v == -4) {
            return -4;
        } else if (v == -5) {
            return -5;
        } else if (r != -2 && v != -1) {
            r = -6;
        }
    }
    return r;
}
